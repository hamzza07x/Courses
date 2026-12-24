/* File Compression Utility: canonical Huffman coding (portable C17).
 * Usage:  ./file_compression_utility c INPUT OUTPUT      compress
 *         ./file_compression_utility d INPUT OUTPUT      decompress (verifies a CRC-32 of the original data)
 *         ./file_compression_utility t INPUT             test: compress in memory-of-stream style, decompress and compare (prints ratio)
 * Container format (little-endian):
 *   "HUF1" | original_size u64 | crc32 u32 | 256 code lengths (1 byte each, 0 = symbol unused) | bit stream (MSB first)
 * Only the code LENGTHS are stored: both sides rebuild identical "canonical" codes from them.
 * Educational: Huffman is a statistical coder (no repeated-string matching like DEFLATE/LZ77), so ratios are modest. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_BITS 24
#define SYMS 256

static uint32_t crc_update(uint32_t crc, const unsigned char *p, size_t n)
{
    static uint32_t table[256]; static int ready;
    if (!ready) { for (uint32_t i = 0; i < 256; i++) { uint32_t c = i; for (int k = 0; k < 8; k++) c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1; table[i] = c; } ready = 1; }
    while (n--) crc = table[(crc ^ *p++) & 0xFF] ^ (crc >> 8);
    return crc;
}

/* ---------------- building code lengths with a min-heap of nodes ---------------- */
typedef struct { uint64_t freq; int left, right; int sym; } Node;
static Node nodes[2 * SYMS];
static int heap[2 * SYMS], heap_n;
static int less(int a, int b) { return nodes[a].freq < nodes[b].freq || (nodes[a].freq == nodes[b].freq && a < b); }   /* tie-break makes output deterministic */
static void hpush(int x) { int i = heap_n++; heap[i] = x; while (i > 0 && less(heap[i], heap[(i - 1) / 2])) { int t = heap[i]; heap[i] = heap[(i - 1) / 2]; heap[(i - 1) / 2] = t; i = (i - 1) / 2; } }
static int hpop(void)
{
    int top = heap[0]; heap[0] = heap[--heap_n]; int i = 0;
    for (;;) { int l = 2 * i + 1, r = l + 1, m = i; if (l < heap_n && less(heap[l], heap[m])) m = l; if (r < heap_n && less(heap[r], heap[m])) m = r; if (m == i) break; int t = heap[i]; heap[i] = heap[m]; heap[m] = t; i = m; }
    return top;
}
static void assign_depth(int n, int depth, unsigned char *len)
{
    if (nodes[n].sym >= 0) { len[nodes[n].sym] = (unsigned char)(depth ? depth : 1); return; }   /* a lone symbol still needs 1 bit */
    assign_depth(nodes[n].left, depth + 1, len); assign_depth(nodes[n].right, depth + 1, len);
}
static int build_lengths(const uint64_t *freq_in, unsigned char *len)
{
    uint64_t freq[SYMS]; memcpy(freq, freq_in, sizeof freq);
    for (;;) {
        int n = 0; heap_n = 0; memset(len, 0, SYMS);
        for (int s = 0; s < SYMS; s++) if (freq[s]) { nodes[n] = (Node){freq[s], -1, -1, s}; hpush(n++); }
        if (n == 0) return 0;
        while (heap_n > 1) { int a = hpop(), b = hpop(); nodes[n] = (Node){nodes[a].freq + nodes[b].freq, a, b, -1}; hpush(n++); }
        assign_depth(hpop(), 0, len);
        int maxl = 0; for (int s = 0; s < SYMS; s++) if (len[s] > maxl) maxl = len[s];
        if (maxl <= MAX_BITS) return 1;
        for (int s = 0; s < SYMS; s++) if (freq[s]) freq[s] = (freq[s] + 1) / 2;       /* flatten the distribution and retry: caps code length */
    }
}

/* canonical code assignment: shorter codes first, equal lengths ordered by symbol value */
static void canonical(const unsigned char *len, uint32_t *code, int *count, int *first_sym_index, int *order, uint32_t *first_code)
{
    memset(count, 0, (MAX_BITS + 1) * sizeof *count);
    for (int s = 0; s < SYMS; s++) count[len[s]]++;
    count[0] = 0;
    uint32_t base = 0; int idx = 0;
    for (int l = 1; l <= MAX_BITS; l++) {
        base = (base + (uint32_t)count[l - 1]) << 1;                       /* first code of length l (zlib/DEFLATE canonical rule) */
        first_code[l] = base; first_sym_index[l] = idx;
        uint32_t c = base;
        for (int s = 0; s < SYMS; s++) if (len[s] == l) { code[s] = c++; order[idx++] = s; }
    }
}

/* ---------------- bit I/O ---------------- */
typedef struct { FILE *fp; unsigned char buf; int nbits; uint64_t bytes; } BitWriter;
static int bw_put(BitWriter *w, uint32_t code, int len)
{
    for (int i = len - 1; i >= 0; i--) {
        w->buf = (unsigned char)((w->buf << 1) | ((code >> i) & 1u));
        if (++w->nbits == 8) { if (fputc(w->buf, w->fp) == EOF) return 0; w->bytes++; w->buf = 0; w->nbits = 0; }
    }
    return 1;
}
static int bw_flush(BitWriter *w) { if (w->nbits) { w->buf = (unsigned char)(w->buf << (8 - w->nbits)); if (fputc(w->buf, w->fp) == EOF) return 0; w->bytes++; w->nbits = 0; } return 1; }
typedef struct { FILE *fp; int cur, left; } BitReader;
static int br_bit(BitReader *r)
{
    if (r->left == 0) { r->cur = fgetc(r->fp); if (r->cur == EOF) return -1; r->left = 8; }
    r->left--; return (r->cur >> r->left) & 1;
}
static void put_le(unsigned char *p, uint64_t v, int n) { for (int i = 0; i < n; i++) p[i] = (unsigned char)(v >> (8 * i)); }
static uint64_t get_le(const unsigned char *p, int n) { uint64_t v = 0; for (int i = 0; i < n; i++) v |= (uint64_t)p[i] << (8 * i); return v; }

static int compress(const char *in_path, const char *out_path, uint64_t *orig, uint64_t *comp)
{
    FILE *in = fopen(in_path, "rb"); if (!in) { perror(in_path); return 1; }
    uint64_t freq[SYMS] = {0}, size = 0; uint32_t crc = 0xFFFFFFFFu; unsigned char buf[65536]; size_t n;
    while ((n = fread(buf, 1, sizeof buf, in)) > 0) { for (size_t i = 0; i < n; i++) freq[buf[i]]++; crc = crc_update(crc, buf, n); size += n; }   /* pass 1: statistics */
    if (ferror(in)) { perror("read"); fclose(in); return 1; }
    crc = ~crc;
    unsigned char len[SYMS]; uint32_t code[SYMS] = {0}; int count[MAX_BITS + 1], first_idx[MAX_BITS + 1], order[SYMS]; uint32_t first_code[MAX_BITS + 1];
    build_lengths(freq, len); canonical(len, code, count, first_idx, order, first_code);
    FILE *out = fopen(out_path, "wb"); if (!out) { perror(out_path); fclose(in); return 1; }
    unsigned char hdr[4 + 8 + 4 + SYMS] = {'H', 'U', 'F', '1'};
    put_le(hdr + 4, size, 8); put_le(hdr + 12, crc, 4); memcpy(hdr + 16, len, SYMS);
    if (fwrite(hdr, 1, sizeof hdr, out) != sizeof hdr) { perror("write"); fclose(in); fclose(out); return 1; }
    rewind(in);
    BitWriter w = {out, 0, 0, 0}; int ok = 1;
    while (ok && (n = fread(buf, 1, sizeof buf, in)) > 0) for (size_t i = 0; i < n && ok; i++) ok = bw_put(&w, code[buf[i]], len[buf[i]]);      /* pass 2: encode */
    ok = ok && bw_flush(&w);
    fclose(in); if (fclose(out) != 0) ok = 0;
    if (!ok) { fprintf(stderr, "write error\n"); return 1; }
    *orig = size; *comp = sizeof hdr + w.bytes;
    return 0;
}

static int decompress(const char *in_path, const char *out_path, uint64_t *orig)
{
    FILE *in = fopen(in_path, "rb"); if (!in) { perror(in_path); return 1; }
    unsigned char hdr[4 + 8 + 4 + SYMS];
    if (fread(hdr, 1, sizeof hdr, in) != sizeof hdr || memcmp(hdr, "HUF1", 4) != 0) { fprintf(stderr, "%s: not a HUF1 file (bad magic or truncated header)\n", in_path); fclose(in); return 2; }
    uint64_t size = get_le(hdr + 4, 8); uint32_t want_crc = (uint32_t)get_le(hdr + 12, 4); unsigned char *len = hdr + 16;
    uint32_t kraft_sum_check = 0; int used = 0;                                         /* validate the code: Kraft inequality sum(2^-len) <= 1 */
    for (int s = 0; s < SYMS; s++) { if (len[s] > MAX_BITS) { fprintf(stderr, "corrupt header: code length too large\n"); fclose(in); return 2; } if (len[s]) { used++; kraft_sum_check += 1u << (MAX_BITS - len[s]); } }
    if ((size > 0 && used == 0) || kraft_sum_check > (1u << MAX_BITS)) { fprintf(stderr, "corrupt header: invalid code lengths\n"); fclose(in); return 2; }
    uint32_t code[SYMS] = {0}; int count[MAX_BITS + 1], first_idx[MAX_BITS + 1], order[SYMS]; uint32_t first_code[MAX_BITS + 1];
    canonical(len, code, count, first_idx, order, first_code);
    FILE *out = fopen(out_path, "wb"); if (!out) { perror(out_path); fclose(in); return 1; }
    BitReader r = {in, 0, 0}; uint32_t crc = 0xFFFFFFFFu; unsigned char obuf[65536]; size_t on = 0; uint64_t produced = 0; int err = 0;
    while (produced < size && !err) {
        uint32_t c = 0; int l = 0, found = -1;
        while (l < MAX_BITS) {                                                           /* canonical decode: extend the code one bit at a time */
            int b = br_bit(&r); if (b < 0) { err = 3; break; }
            c = (c << 1) | (uint32_t)b; l++;
            if (count[l] && c - first_code[l] < (uint32_t)count[l] && c >= first_code[l]) { found = order[first_idx[l] + (int)(c - first_code[l])]; break; }
        }
        if (err) break;
        if (found < 0) { err = 4; break; }
        obuf[on++] = (unsigned char)found; produced++;
        if (on == sizeof obuf) { crc = crc_update(crc, obuf, on); if (fwrite(obuf, 1, on, out) != on) { err = 5; break; } on = 0; }
    }
    if (!err && on) { crc = crc_update(crc, obuf, on); if (fwrite(obuf, 1, on, out) != on) err = 5; }
    fclose(in); if (fclose(out) != 0 && !err) err = 5;
    if (!err && ~crc != want_crc) err = 6;
    static const char *msgs[] = {"", "", "", "unexpected end of compressed data (truncated file)", "invalid code in bit stream (corrupt data)", "write error", "CRC mismatch: data is corrupt"};
    if (err) { fprintf(stderr, "decompress failed: %s\n", msgs[err]); remove(out_path); return 2; }
    *orig = size; return 0;
}

static int files_equal(const char *a, const char *b)
{
    FILE *x = fopen(a, "rb"), *y = fopen(b, "rb"); int eq = x && y;
    while (eq) { int c1 = fgetc(x), c2 = fgetc(y); if (c1 != c2) eq = 0; if (c1 == EOF || c2 == EOF) break; }
    if (x) { fclose(x); }
    if (y) { fclose(y); }
    return eq;
}

int main(int argc, char *argv[])
{
    uint64_t o = 0, c = 0;
    if (argc == 4 && strcmp(argv[1], "c") == 0) {
        if (compress(argv[2], argv[3], &o, &c) != 0) return 1;
        printf("compressed %llu -> %llu bytes (%.1f%% of original)\n", (unsigned long long)o, (unsigned long long)c, o ? 100.0 * (double)c / (double)o : 0.0);
        return 0;
    }
    if (argc == 4 && strcmp(argv[1], "d") == 0) { if (decompress(argv[2], argv[3], &o) != 0) return 1; printf("decompressed %llu bytes, CRC verified\n", (unsigned long long)o); return 0; }
    if (argc == 3 && strcmp(argv[1], "t") == 0) {
        char z[4096], r[4096]; snprintf(z, sizeof z, "%s.huf.tmp", argv[2]); snprintf(r, sizeof r, "%s.out.tmp", argv[2]);
        int rc = compress(argv[2], z, &o, &c) || decompress(z, r, &o); int same = rc == 0 && files_equal(argv[2], r);
        printf("%s: %llu -> %llu bytes (%.1f%%), round trip %s\n", argv[2], (unsigned long long)o, (unsigned long long)c, o ? 100.0 * (double)c / (double)o : 0.0, same ? "OK" : "FAILED");
        remove(z); remove(r); return same ? 0 : 1;
    }
    fprintf(stderr, "usage: %s c|d INPUT OUTPUT   or   %s t INPUT\n", argv[0], argv[0]);
    return 2;
}
