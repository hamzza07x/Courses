#ifndef KVDB_H
#define KVDB_H
/* kvdb: a tiny persistent key-value store in the log-structured ("Bitcask") style.
 *   - All writes APPEND a record to a single data file; nothing is modified in place.
 *   - An in-memory hash index maps each live key to the file offset of its latest record.
 *   - Deleting appends a tombstone record. compact() rewrites the file with only live records.
 *   - Every record carries a CRC-32; on open, the file is scanned: a torn/corrupt tail (e.g. after a crash) is truncated.
 * File record layout (all integers little-endian, written byte by byte, independent of struct padding):
 *   [crc32:4][flags:1][key_len:4][val_len:4][key bytes][value bytes]        crc covers everything after the crc field. */
#include <stddef.h>
#include <stdint.h>

#define KVDB_MAX_KEY 256u
#define KVDB_MAX_VALUE (1u << 20)

typedef struct KvEntry { char *key; uint64_t offset; uint32_t val_len; struct KvEntry *next; } KvEntry;
typedef struct {
    char *path; void *fp;                       /* FILE * (kept as void * to keep <stdio.h> out of the header) */
    KvEntry **buckets; size_t nbuckets, live_keys;
    uint64_t file_size, garbage_bytes;          /* bytes belonging to overwritten/deleted records */
    unsigned recovered_bytes_dropped;           /* bytes truncated during recovery (0 for a clean file) */
} KvDb;

typedef enum { KV_OK = 0, KV_NOT_FOUND, KV_IO, KV_NOMEM, KV_BAD_ARG, KV_CORRUPT } KvStatus;

KvStatus kv_open(KvDb *db, const char *path);
KvStatus kv_put(KvDb *db, const char *key, const void *val, size_t len);
KvStatus kv_get(KvDb *db, const char *key, void **val_out, size_t *len_out);     /* caller frees *val_out */
KvStatus kv_delete(KvDb *db, const char *key);
KvStatus kv_compact(KvDb *db);
void     kv_foreach(const KvDb *db, void (*fn)(const char *key, uint32_t val_len, void *ctx), void *ctx);   /* unordered */
void     kv_close(KvDb *db);
const char *kv_status_str(KvStatus s);
uint32_t crc32_of(const void *data, size_t len, uint32_t seed);
#endif
