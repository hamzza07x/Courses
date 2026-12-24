/*
 * Module 30: INTENTIONALLY VULNERABLE programs for memory-safety study. NEVER deploy or copy.
 * Purpose: let you SEE what AddressSanitizer reports for each bug class so you can recognize it.
 * No exploit payloads are provided or needed: the crash/report itself is the lesson.
 * Usage: ./vuln <case> [text]
 * Build: gcc -std=c17 -g -O0 -fno-stack-protector -fsanitize=address,undefined vulnerable_examples.c -o vuln
 * Cases: stack-overflow, heap-overflow, int-overflow-alloc, off-by-one, format-string, use-after-free
 * Note: with -O2 (and glibc's _FORTIFY_SOURCE) GCC itself warns '-Wstringop-overflow' about the planted strcpy bug.
 *       That warning is expected and is a good example of a static analysis catching a real defect.
 */
#define _POSIX_C_SOURCE 200809L          /* for strdup */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static void stack_overflow(const char *text)          /* CWE-121, CWE-120: copy without size check into a stack buffer */
{
    char name[16];
    strcpy(name, text);                                /* BUG: text may be longer than 15 chars. FIX: copy_checked()/snprintf */
    printf("hello %s\n", name);
}
static void heap_overflow(const char *text)           /* CWE-122 */
{
    char *buf = malloc(8);
    if (!buf) return;
    memcpy(buf, text, strlen(text) + 1);               /* BUG: length comes from the input, not from the allocation */
    printf("stored %s\n", buf);
    free(buf);
}
static void int_overflow_alloc(const char *text)      /* CWE-190 -> CWE-122 */
{
    uint32_t count = (uint32_t)strtoul(text, NULL, 10);          /* attacker-chosen, e.g. 1073741825 */
    uint32_t bytes = count * 4u;                                  /* BUG: wraps modulo 2^32 (count=1073741825 -> 4) */
    uint32_t *a = malloc(bytes);
    if (!a) return;
    printf("allocated %u bytes for %u elements\n", bytes, count);
    for (uint32_t i = 0; i < count && i < 8; i++) a[i] = i;      /* writes past the tiny allocation */
    free(a);
}
static void off_by_one(const char *text)              /* CWE-193 */
{
    char buf[8];
    size_t n = strlen(text);
    if (n <= sizeof buf) { memcpy(buf, text, n); buf[n] = '\0'; }   /* BUG: should be n < sizeof buf (no room for the terminator) */
    printf("copied %zu chars\n", n);
}
static void format_string(const char *text)           /* CWE-134 */
{
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wformat-security"   /* intentional: this is the bug being studied */
#endif
    printf(text);                                      /* BUG: attacker controls the format. FIX: printf("%s", text) */
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
    printf("\n");
}
static void use_after_free(const char *text)          /* CWE-416 */
{
    char *volatile p = strdup(text);
    if (!p) return;
    free(p);
    printf("%c\n", p[0]);                              /* BUG: freed memory read. FIX: p = NULL after free, clear ownership */
}

int main(int argc, char *argv[])
{
    if (argc < 2) { puts("cases: stack-overflow heap-overflow int-overflow-alloc off-by-one format-string use-after-free   (second argument = text)"); return 0; }
    const char *text = argc > 2 ? argv[2] : "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
    if (!strcmp(argv[1], "stack-overflow")) stack_overflow(text);
    else if (!strcmp(argv[1], "heap-overflow")) heap_overflow(text);
    else if (!strcmp(argv[1], "int-overflow-alloc")) int_overflow_alloc(argc > 2 ? argv[2] : "1073741825");
    else if (!strcmp(argv[1], "off-by-one")) off_by_one(argc > 2 ? argv[2] : "12345678");
    else if (!strcmp(argv[1], "format-string")) format_string(argc > 2 ? argv[2] : "%s");
    else if (!strcmp(argv[1], "use-after-free")) use_after_free(text);
    else { fprintf(stderr, "unknown case\n"); return 1; }
    return 0;
}
