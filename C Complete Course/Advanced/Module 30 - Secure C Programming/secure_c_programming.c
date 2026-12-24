/*
 * Module 30: Secure C Programming                    (C17)
 * The SAFE patterns that prevent the vulnerability classes in the README. Every function here is
 * well-defined for hostile input. The deliberately vulnerable companion is vulnerable_examples.c.
 * Build hardened: gcc -std=c17 -O2 -Wall -Wextra -Wpedantic -Wformat=2 -Wformat-security -D_FORTIFY_SOURCE=2 \
 *                     -fstack-protector-strong -fPIE -pie -Wl,-z,relro,-z,now secure_c_programming.c -o secure
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>
#include <errno.h>
#include <stdbool.h>

/* ---------- 1. secure string handling (CWE-120/121/122, CERT STR31-C) -------- */
typedef enum { COPY_OK, COPY_TRUNCATED, COPY_BAD_ARGS } CopyResult;
static size_t bounded_len(const char *s, size_t max) { size_t i = 0; while (i < max && s[i] != '\0') i++; return i; }   /* portable strnlen */
static CopyResult copy_checked(char *dst, size_t dst_size, const char *src)   /* always terminates; tells the caller about truncation */
{
    if (!dst || !src || dst_size == 0) return COPY_BAD_ARGS;
    size_t n = bounded_len(src, dst_size);                                     /* never reads more than dst_size bytes of src */
    if (n == dst_size) { memcpy(dst, src, dst_size - 1); dst[dst_size - 1] = '\0'; return COPY_TRUNCATED; }
    memcpy(dst, src, n + 1);
    return COPY_OK;
}

/* ---------- 2. integer overflow before allocation (CWE-190/680, INT30-C, MEM35-C) */
static bool mul_overflows(size_t a, size_t b, size_t *out) { if (b != 0 && a > SIZE_MAX / b) return true; *out = a * b; return false; }
static void *alloc_array(size_t count, size_t elem)
{
    size_t bytes;
    if (mul_overflows(count, elem, &bytes)) { errno = ENOMEM; return NULL; }   /* refuse instead of allocating a tiny wrapped size */
    return calloc(1, bytes ? bytes : 1);
}

/* ---------- 3. input validation (CWE-20, CWE-22 path traversal) ------------- */
static bool parse_port(const char *s, uint16_t *out)
{
    if (!s || !*s) return false;
    char *end; errno = 0; long v = strtol(s, &end, 10);
    if (errno || *end != '\0' || v < 1 || v > 65535) return false;
    *out = (uint16_t)v; return true;
}
static bool safe_filename(const char *name)                                     /* allow-list, never a deny-list */
{
    size_t n = name ? bounded_len(name, 256) : 0;
    if (n == 0 || n >= 64 || name[0] == '.') return false;                      /* rejects "", too long, hidden files, "..", "." */
    for (size_t i = 0; i < n; i++) {
        char c = name[i];
        bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '.';
        if (!ok) return false;                                                  /* no '/', '\\', NUL tricks, spaces, '%' */
    }
    return true;
}
/* parse a length-prefixed packet: [1 byte length][payload]. Never trust the length field. */
static int parse_packet(const uint8_t *data, size_t size, char *out, size_t out_size)
{
    if (size < 1) return -1;
    size_t len = data[0];
    if (len > size - 1) return -2;                                              /* claimed length exceeds the actual data (the Heartbleed class of bug) */
    if (len >= out_size) return -3;
    memcpy(out, data + 1, len); out[len] = '\0';
    return (int)len;
}

/* ---------- 4. memory safety helpers (CWE-415/416/401, MEM30-C, MEM31-C) ----- */
#define SAFE_FREE(p) do { free(p); (p) = NULL; } while (0)                      /* later free(NULL) is harmless, later use crashes cleanly */
static void secure_zero(void *p, size_t n)                                      /* the compiler may delete a plain memset before free(): use a volatile pointer */
{
    volatile unsigned char *v = p;
    while (n--) *v++ = 0;                                                       /* alternatives: explicit_bzero (glibc/BSD), memset_explicit (C23), memset_s (Annex K, optional) */
}
static bool constant_time_equal(const void *a, const void *b, size_t n)         /* no early exit: timing does not reveal the first differing byte */
{
    const unsigned char *x = a, *y = b; unsigned char diff = 0;
    for (size_t i = 0; i < n; i++) diff |= (unsigned char)(x[i] ^ y[i]);
    return diff == 0;
}

int main(void)
{
    printf("=== secure string handling ===\n");
    char small[8];
    CopyResult r1 = copy_checked(small, sizeof small, "short");
    printf("copy \"short\" into 8 bytes: %s -> \"%s\"\n", r1 == COPY_OK ? "ok" : "problem", small);
    CopyResult r2 = copy_checked(small, sizeof small, "far too long for this buffer");
    printf("copy long string into 8 bytes: %s -> \"%s\" (terminated, no overflow)\n", r2 == COPY_TRUNCATED ? "truncation reported" : "?", small);
    char buf[8];
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wformat-truncation"   /* GCC-specific: this truncation is the point of the demo */
#endif
    int need = snprintf(buf, sizeof buf, "%s", "0123456789");
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
    printf("snprintf truncation check: needed %d chars, buffer holds %zu -> %s\n", need, sizeof buf - 1, (size_t)need >= sizeof buf ? "truncated, detected" : "fits");
    printf("avoid: gets (removed), strcpy/strcat/sprintf without size proof, scanf(\"%%s\"), strncpy as 'safe strcpy' (may not terminate). Prefer snprintf/memcpy with checked lengths.\n");

    printf("\n=== integer overflow before allocation ===\n");
    size_t n = SIZE_MAX / 4 + 2;
    int *evil = alloc_array(n, sizeof(int));
    printf("alloc_array(SIZE_MAX/4+2, 4): %s (naive n*4 would wrap to a tiny size, then writes overflow the heap)\n", evil ? "allocated?!" : "rejected");
    int *ok = alloc_array(100, sizeof(int));
    printf("alloc_array(100, 4): %s, zeroed first element = %d\n", ok ? "allocated" : "failed", ok ? ok[0] : -1);
    SAFE_FREE(ok); SAFE_FREE(ok);                                               /* second SAFE_FREE is harmless: ok is NULL */
    printf("SAFE_FREE twice on the same variable: no double free (pointer was set to NULL)\n");

    printf("\n=== format strings (CWE-134, FIO30-C) ===\n");
    const char *user_input = "%s%s%s%n";                                        /* attacker-controlled text */
    printf("%s\n", user_input);                                                 /* CORRECT: data is an argument, never the format */
    printf("(printf(user_input) would let %%n/%%s read/write memory: always use a constant format string; -Wformat-security warns)\n");

    printf("\n=== input validation (allow-lists, bounds) ===\n");
    uint16_t port = 0;
    printf("parse_port: \"8080\"=%d \"0\"=%d \"70000\"=%d \"80a\"=%d \"\"=%d\n", parse_port("8080", &port), parse_port("0", &port), parse_port("70000", &port), parse_port("80a", &port), parse_port("", &port));
    printf("safe_filename: report-1.txt=%d ../etc/passwd=%d .hidden=%d \"a b\"=%d /abs=%d\n", safe_filename("report-1.txt"), safe_filename("../etc/passwd"), safe_filename(".hidden"), safe_filename("a b"), safe_filename("/abs"));
    uint8_t good[] = {5, 'h', 'e', 'l', 'l', 'o'}, lie[] = {200, 'x'}; char out[16];
    printf("packet honest: %d, packet claiming 200 bytes but holding 1: %d (rejected), tiny output buffer: %d\n", parse_packet(good, sizeof good, out, sizeof out), parse_packet(lie, sizeof lie, out, sizeof out), parse_packet(good, sizeof good, out, 3));

    printf("\n=== secrets and timing ===\n");
    char secret[16] = "hunter2-secret";
    secure_zero(secret, sizeof secret);
    printf("secret wiped with a volatile loop: first byte now %d\n", secret[0]);
    printf("constant_time_equal(\"abcd\",\"abcd\")=%d (\"abcd\",\"abce\")=%d\n", constant_time_equal("abcd", "abcd", 4), constant_time_equal("abcd", "abce", 4));

    printf("\n=== compiler/OS mitigations (defense in depth, NOT a substitute for correct code) ===\n");
    printf("stack canaries -fstack-protector-strong | FORTIFY_SOURCE=2/3 with -O2 | PIE + ASLR | NX/DEP | full RELRO (-Wl,-z,relro,-z,now) | CFI (clang) | sanitizers in testing\n");
    return 0;
}
