/*
 * Module 19: Bitwise Programming                    (C17)
 * Demonstrates: & | ^ ~ << >>, masks, set/clear/toggle/check, bit fields,
 * and practical uses (flags, parity, power of two, swap, packing).
 * Rule: use UNSIGNED types for bit manipulation.
 */
#include <stdio.h>
#include <stdint.h>

static void print_bits(const char *label, uint8_t v)
{
    printf("%-14s = ", label);
    for (int i = 7; i >= 0; i--) putchar((v >> i) & 1u ? '1' : '0');
    printf("  (%3u, 0x%02X)\n", v, v);
}

#define SET_BIT(x, n)    ((x) |  (1u << (n)))
#define CLEAR_BIT(x, n)  ((x) & ~(1u << (n)))
#define TOGGLE_BIT(x, n) ((x) ^  (1u << (n)))
#define CHECK_BIT(x, n)  (((x) >> (n)) & 1u)

static unsigned count_set_bits(uint32_t v) { unsigned c = 0; while (v) { v &= v - 1; c++; } return c; }   /* Kernighan */
static int is_power_of_two(uint32_t v) { return v != 0 && (v & (v - 1)) == 0; }

struct PackedDate { unsigned day : 5; unsigned month : 4; unsigned year_offset : 7; };   /* bit fields: 16 bits of data */

enum { PERM_READ = 1u << 2, PERM_WRITE = 1u << 1, PERM_EXEC = 1u << 0 };

int main(void)
{
    uint8_t a = 0xCA, b = 0x6D;                         /* 1100 1010 and 0110 1101 */
    printf("=== operators ===\n");
    print_bits("a", a); print_bits("b", b);
    print_bits("a & b", (uint8_t)(a & b));              /* AND: 1 only if both 1 */
    print_bits("a | b", (uint8_t)(a | b));              /* OR: 1 if either is 1 */
    print_bits("a ^ b", (uint8_t)(a ^ b));              /* XOR: 1 if bits differ */
    print_bits("~a", (uint8_t)~a);                      /* NOT flips every bit (a is promoted to int first: cast back) */
    print_bits("a << 2", (uint8_t)(a << 2));            /* left shift multiplies by 2^n (bits fall off the end) */
    print_bits("a >> 3", (uint8_t)(a >> 3));            /* right shift divides by 2^n (unsigned: zeros come in) */

    printf("\n=== set / clear / toggle / check ===\n");
    uint8_t flags = 0;
    flags = (uint8_t)SET_BIT(flags, 3);    print_bits("set bit 3", flags);
    flags = (uint8_t)SET_BIT(flags, 0);    print_bits("set bit 0", flags);
    flags = (uint8_t)TOGGLE_BIT(flags, 7); print_bits("toggle bit 7", flags);
    flags = (uint8_t)CLEAR_BIT(flags, 3);  print_bits("clear bit 3", flags);
    printf("check bit 0 = %u, bit 3 = %u\n", CHECK_BIT(flags, 0), CHECK_BIT(flags, 3));
    uint8_t value = 0xB7, mask = 0x0F;                  /* masking: extract the low nibble / high nibble */
    printf("mask 0x0F of 0xB7 = 0x%X, high nibble = 0x%X\n", value & mask, value >> 4);

    printf("\n=== practical applications ===\n");
    unsigned perms = PERM_READ | PERM_WRITE;
    printf("permissions rw-: %c%c%c\n", (perms & PERM_READ) ? 'r' : '-', (perms & PERM_WRITE) ? 'w' : '-', (perms & PERM_EXEC) ? 'x' : '-');
    printf("set bits in 0xF0F0 = %u; is_power_of_two(64)=%d (96)=%d\n", count_set_bits(0xF0F0u), is_power_of_two(64), is_power_of_two(96));
    printf("n & 1 tests odd: 7 -> %u, 8 -> %u; x << 3 == x*8: %d\n", 7u & 1u, 8u & 1u, (5 << 3) == 5 * 8);
    uint32_t x = 12, y = 30;
    x ^= y; y ^= x; x ^= y;                             /* XOR swap (educational; use a temp in real code) */
    printf("XOR swap: x=%u y=%u\n", x, y);
    uint8_t r = 200, g = 100, bl = 50;
    uint32_t rgb = ((uint32_t)r << 16) | ((uint32_t)g << 8) | bl;     /* packing three bytes into one word */
    printf("packed RGB = 0x%06X -> r=%u g=%u b=%u\n", (unsigned)rgb, (unsigned)((rgb >> 16) & 0xFF), (unsigned)((rgb >> 8) & 0xFF), (unsigned)(rgb & 0xFF));

    printf("\n=== bit fields ===\n");
    struct PackedDate d = {.day = 25, .month = 12, .year_offset = 26};      /* year 2000 + 26 */
    printf("date %u-%u-%u stored in sizeof=%zu bytes (layout is implementation-defined; do not use for portable file formats)\n",
           d.day, d.month, 2000u + d.year_offset, sizeof d);
    printf("\nWarnings: shifting by >= width or a negative count is undefined; shifting a negative value or into the sign bit is undefined/implementation-defined.\n");
    return 0;
}
