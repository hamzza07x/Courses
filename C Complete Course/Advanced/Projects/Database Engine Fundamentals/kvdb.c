#include "kvdb.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------- CRC-32 (IEEE 802.3, reflected, polynomial 0xEDB88320), table computed on first use ---------- */
uint32_t crc32_of(const void *data, size_t len, uint32_t seed)
{
    static uint32_t table[256]; static int ready;
    if (!ready) { for (uint32_t i = 0; i < 256; i++) { uint32_t c = i; for (int k = 0; k < 8; k++) c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1; table[i] = c; } ready = 1; }
    uint32_t c = ~seed; const unsigned char *p = data;
    while (len--) c = table[(c ^ *p++) & 0xFF] ^ (c >> 8);
    return ~c;
}
static void put_u32(unsigned char *p, uint32_t v) { p[0] = (unsigned char)v; p[1] = (unsigned char)(v >> 8); p[2] = (unsigned char)(v >> 16); p[3] = (unsigned char)(v >> 24); }
static uint32_t get_u32(const unsigned char *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }

#define HDR 13u                                   /* crc(4) + flags(1) + key_len(4) + val_len(4) */
enum { FLAG_LIVE = 1, FLAG_TOMBSTONE = 2 };

static size_t hash_key(const char *s) { size_t h = 5381; while (*s) h = h * 33 + (unsigned char)*s++; return h; }
static KvEntry *index_find(const KvDb *db, const char *key, KvEntry ***link)
{
    KvEntry **pp = &db->buckets[hash_key(key) % db->nbuckets];
    for (; *pp; pp = &(*pp)->next) if (strcmp((*pp)->key, key) == 0) { if (link) *link = pp; return *pp; }
    if (link) *link = pp;
    return NULL;
}
static KvStatus index_set(KvDb *db, const char *key, uint64_t off, uint32_t vlen)
{
    KvEntry **link; KvEntry *e = index_find(db, key, &link);
    if (e) { db->garbage_bytes += HDR + strlen(key) + e->val_len; e->offset = off; e->val_len = vlen; return KV_OK; }
    e = malloc(sizeof *e); if (!e) return KV_NOMEM;
    e->key = malloc(strlen(key) + 1); if (!e->key) { free(e); return KV_NOMEM; }
    strcpy(e->key, key); e->offset = off; e->val_len = vlen; e->next = NULL; *link = e; db->live_keys++;
    return KV_OK;
}
static void index_remove(KvDb *db, const char *key)
{
    KvEntry **link; KvEntry *e = index_find(db, key, &link);
    if (!e) return;
    db->garbage_bytes += HDR + strlen(key) + e->val_len;
    *link = e->next; free(e->key); free(e); db->live_keys--;
}
static void index_clear(KvDb *db) { for (size_t i = 0; i < db->nbuckets; i++) { KvEntry *e = db->buckets[i]; while (e) { KvEntry *n = e->next; free(e->key); free(e); e = n; } db->buckets[i] = NULL; } db->live_keys = 0; }

/* Append one record; returns its offset. */
static KvStatus append_record(KvDb *db, unsigned flags, const char *key, const void *val, size_t vlen, uint64_t *off_out)
{
    size_t klen = strlen(key), total = HDR + klen + vlen;
    unsigned char *buf = malloc(total); if (!buf) return KV_NOMEM;
    buf[4] = (unsigned char)flags; put_u32(buf + 5, (uint32_t)klen); put_u32(buf + 9, (uint32_t)vlen);
    memcpy(buf + HDR, key, klen); if (vlen) memcpy(buf + HDR + klen, val, vlen);
    put_u32(buf, crc32_of(buf + 4, total - 4, 0));
    FILE *fp = db->fp;
    KvStatus st = KV_OK;
    if (fseek(fp, 0, SEEK_END) != 0 || fwrite(buf, 1, total, fp) != total || fflush(fp) != 0) st = KV_IO;       /* fsync(fileno(fp)) would add durability on POSIX */
    free(buf);
    if (st == KV_OK) { *off_out = db->file_size; db->file_size += total; }
    return st;
}


/* Standard C has no truncate(): copy the good prefix to a temporary file and swap it in (POSIX could use truncate()/ftruncate()).
 * remove() before rename() because rename over an existing file is not portable (fails on Windows); the tiny window between
 * the two calls is a known limitation, documented in the README. */
static KvStatus truncate_file(KvDb *db, uint64_t keep)
{
    KvStatus st = KV_IO;
    FILE *in = db->fp; db->fp = NULL;
    char *tmp = malloc(strlen(db->path) + 8); if (!tmp) { fclose(in); return KV_NOMEM; }
    sprintf(tmp, "%s.tmp", db->path);
    FILE *out = fopen(tmp, "wb");
    if (out) {
        unsigned char chunk[4096]; uint64_t left = keep; int ok = (fseek(in, 0, SEEK_SET) == 0);
        while (ok && left) { size_t n = left < sizeof chunk ? (size_t)left : sizeof chunk; ok = fread(chunk, 1, n, in) == n && fwrite(chunk, 1, n, out) == n; left -= n; }
        ok = (fclose(out) == 0) && ok;
        fclose(in); in = NULL;
        if (ok) { remove(db->path); if (rename(tmp, db->path) == 0) st = KV_OK; }
        else remove(tmp);
    } else fclose(in);
    free(tmp);
    if (st == KV_OK) { db->fp = fopen(db->path, "r+b"); if (!db->fp) st = KV_IO; }
    return st;
}

/* Scan the file, rebuild the index, stop at the first bad/truncated record and truncate it away. */
static KvStatus recover(KvDb *db)
{
    FILE *fp = db->fp; uint64_t pos = 0; unsigned char hdr[HDR];
    rewind(fp);
    for (;;) {
        size_t got = fread(hdr, 1, HDR, fp);
        if (got == 0) break;
        if (got < HDR) break;                                                      /* torn header */
        uint32_t klen = get_u32(hdr + 5), vlen = get_u32(hdr + 9);
        if (klen == 0 || klen > KVDB_MAX_KEY || vlen > KVDB_MAX_VALUE) break;      /* garbage lengths */
        size_t body = (size_t)klen + vlen; unsigned char *rec = malloc(HDR + body); if (!rec) return KV_NOMEM;
        memcpy(rec, hdr, HDR);
        if (fread(rec + HDR, 1, body, fp) != body) { free(rec); break; }           /* torn body */
        if (crc32_of(rec + 4, HDR - 4 + body, 0) != get_u32(rec)) { free(rec); break; }   /* corrupt record */
        char key[KVDB_MAX_KEY + 1]; memcpy(key, rec + HDR, klen); key[klen] = '\0';
        if (memchr(key, '\0', klen)) { free(rec); break; }
        KvStatus st = KV_OK;
        if (rec[4] == FLAG_TOMBSTONE) { index_remove(db, key); db->garbage_bytes += HDR + klen + vlen; }
        else st = index_set(db, key, pos, vlen);
        free(rec);
        if (st != KV_OK) return st;
        pos += HDR + body;
    }
    fseek(fp, 0, SEEK_END); uint64_t actual = (uint64_t)ftell(fp);
    db->file_size = pos;
    if (actual > pos) {                                                            /* drop the damaged tail */
        db->recovered_bytes_dropped = (unsigned)(actual - pos);
        KvStatus st = truncate_file(db, pos);
        if (st != KV_OK) return st;
    }
    return KV_OK;
}

KvStatus kv_open(KvDb *db, const char *path)
{
    memset(db, 0, sizeof *db);
    db->path = malloc(strlen(path) + 1); if (!db->path) return KV_NOMEM;
    strcpy(db->path, path);
    db->nbuckets = 1024; db->buckets = calloc(db->nbuckets, sizeof *db->buckets); if (!db->buckets) { free(db->path); return KV_NOMEM; }
    db->fp = fopen(path, "r+b");
    if (!db->fp) db->fp = fopen(path, "w+b");
    if (!db->fp) { free(db->buckets); free(db->path); return KV_IO; }
    KvStatus st = recover(db);
    if (st != KV_OK) kv_close(db);
    return st;
}
static int valid_key(const char *k) { size_t n = k ? strlen(k) : 0; return n > 0 && n <= KVDB_MAX_KEY; }
KvStatus kv_put(KvDb *db, const char *key, const void *val, size_t len)
{
    if (!valid_key(key) || len > KVDB_MAX_VALUE || (!val && len)) return KV_BAD_ARG;
    uint64_t off; KvStatus st = append_record(db, FLAG_LIVE, key, val, len, &off);
    return st == KV_OK ? index_set(db, key, off, (uint32_t)len) : st;
}
KvStatus kv_get(KvDb *db, const char *key, void **val_out, size_t *len_out)
{
    if (!valid_key(key)) return KV_BAD_ARG;
    KvEntry *e = index_find(db, key, NULL); if (!e) return KV_NOT_FOUND;
    size_t klen = strlen(key); FILE *fp = db->fp;
    unsigned char *v = malloc(e->val_len ? e->val_len : 1); if (!v) return KV_NOMEM;
    if (fseek(fp, (long)(e->offset + HDR + klen), SEEK_SET) != 0 || fread(v, 1, e->val_len, fp) != e->val_len) { free(v); return KV_IO; }
    *val_out = v; *len_out = e->val_len; return KV_OK;
}
KvStatus kv_delete(KvDb *db, const char *key)
{
    if (!valid_key(key)) return KV_BAD_ARG;
    if (!index_find(db, key, NULL)) return KV_NOT_FOUND;
    uint64_t off; KvStatus st = append_record(db, FLAG_TOMBSTONE, key, NULL, 0, &off);
    if (st == KV_OK) { index_remove(db, key); db->garbage_bytes += HDR + strlen(key); }
    return st;
}
KvStatus kv_compact(KvDb *db)
{
    char *tmp = malloc(strlen(db->path) + 12); if (!tmp) return KV_NOMEM;
    sprintf(tmp, "%s.compact", db->path);
    KvDb fresh; memset(&fresh, 0, sizeof fresh);
    fresh.path = tmp; fresh.nbuckets = db->nbuckets; fresh.buckets = calloc(fresh.nbuckets, sizeof *fresh.buckets);
    fresh.fp = fopen(tmp, "w+b");
    if (!fresh.buckets || !fresh.fp) { if (fresh.fp) fclose(fresh.fp); free(fresh.buckets); free(tmp); return KV_IO; }
    KvStatus st = KV_OK;
    for (size_t i = 0; i < db->nbuckets && st == KV_OK; i++)
        for (KvEntry *e = db->buckets[i]; e && st == KV_OK; e = e->next) {
            void *v; size_t n; st = kv_get(db, e->key, &v, &n);
            if (st == KV_OK) { uint64_t off; st = append_record(&fresh, FLAG_LIVE, e->key, v, n, &off); if (st == KV_OK) st = index_set(&fresh, e->key, off, (uint32_t)n); free(v); }
        }
    fclose(fresh.fp); index_clear(&fresh); free(fresh.buckets);
    if (st != KV_OK) { remove(tmp); free(tmp); return st; }
    fclose(db->fp);
    remove(db->path);                                                              /* needed on Windows; POSIX rename() would replace atomically */
    if (rename(tmp, db->path) != 0) { free(tmp); return KV_IO; }
    free(tmp);
    index_clear(db);
    db->fp = fopen(db->path, "r+b"); if (!db->fp) return KV_IO;
    db->garbage_bytes = 0; db->recovered_bytes_dropped = 0;
    return recover(db);                                                            /* rebuild the index from the compacted file */
}
void kv_foreach(const KvDb *db, void (*fn)(const char *, uint32_t, void *), void *ctx)
{
    for (size_t i = 0; i < db->nbuckets; i++) for (const KvEntry *e = db->buckets[i]; e; e = e->next) fn(e->key, e->val_len, ctx);
}
void kv_close(KvDb *db)
{
    if (db->fp) fclose(db->fp);
    if (db->buckets) { index_clear(db); free(db->buckets); }
    free(db->path); memset(db, 0, sizeof *db);
}
const char *kv_status_str(KvStatus s)
{
    static const char *names[] = {"ok", "not found", "I/O error", "out of memory", "bad argument", "corrupt data"};
    return (unsigned)s < sizeof names / sizeof names[0] ? names[s] : "?";
}
