/*
 * Module 15: Unions and Enumerations                (C17)
 * Demonstrates: union declaration/initialization/access, memory sharing,
 * struct vs union, tagged unions, enum constants, typedef, practical uses.
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>

union Number { int i; float f; unsigned char bytes[4]; };      /* all members share the same bytes */
struct NumStruct { int i; float f; unsigned char bytes[4]; };    /* each member has its own bytes */

typedef enum { COLOR_RED, COLOR_GREEN = 5, COLOR_BLUE } Color;   /* constants: 0, 5, 6 */
typedef enum { SHAPE_CIRCLE, SHAPE_RECT, SHAPE_COUNT } ShapeKind;

typedef struct {                                                   /* tagged union: the safe way to use unions */
    ShapeKind kind;
    union { struct { double r; } circle; struct { double w, h; } rect; } u;
} Shape;

static double shape_area(const Shape *s)
{
    switch (s->kind) {
    case SHAPE_CIRCLE: return 3.14159265358979 * s->u.circle.r * s->u.circle.r;
    case SHAPE_RECT:   return s->u.rect.w * s->u.rect.h;
    default:           return 0.0;
    }
}
static const char *color_name(Color c)
{
    switch (c) { case COLOR_RED: return "red"; case COLOR_GREEN: return "green"; case COLOR_BLUE: return "blue"; }
    return "unknown";
}

static void demo_union(void)
{
    union Number n;
    n.i = 0x3F800000;                           /* the bit pattern of 1.0f in IEEE 754 */
    printf("=== union: one block of memory, many views ===\n");
    printf("sizeof(union)=%zu sizeof(struct)=%zu (union is the size of its largest member)\n", sizeof(union Number), sizeof(struct NumStruct));
    printf("n.i = 0x%08X, reading n.f = %.2f (type punning through a union is allowed in C11+; only the last-written member is guaranteed meaningful by the strictest reading)\n", (unsigned)n.i, (double)n.f);
    n.f = 2.0f;
    printf("after n.f = 2.0f, n.i = 0x%08X\n", (unsigned)n.i);
    union Number init = {.f = 0.5f};            /* initialize a named member */
    printf("designated init .f=0.5 -> f=%.1f\n", (double)init.f);
    uint32_t word = 0x01020304u; unsigned char b[4];
    memcpy(b, &word, 4);
    printf("byte order check (endianness): first byte = 0x%02X -> %s-endian\n", b[0], b[0] == 0x04 ? "little" : "big");
}

static void demo_tagged_union(void)
{
    printf("\n=== tagged union ===\n");
    Shape shapes[2] = { {.kind = SHAPE_CIRCLE, .u.circle = {2.0}}, {.kind = SHAPE_RECT, .u.rect = {3.0, 4.0}} };
    for (int i = 0; i < 2; i++) printf("shape %d (%s): area %.2f\n", i, shapes[i].kind == SHAPE_CIRCLE ? "circle" : "rect", shape_area(&shapes[i]));
}

static void demo_enum(void)
{
    printf("\n=== enumerations ===\n");
    Color c = COLOR_GREEN;
    printf("COLOR_RED=%d COLOR_GREEN=%d COLOR_BLUE=%d (auto-increment after an explicit value)\n", COLOR_RED, COLOR_GREEN, COLOR_BLUE);
    printf("c is %s; sizeof(Color)=%zu (an integer type)\n", color_name(c), sizeof(Color));
    for (ShapeKind k = 0; k < SHAPE_COUNT; k++) printf("shape kind %d%s", (int)k, k + 1 < SHAPE_COUNT ? ", " : "\n");
    enum { FLAG_READ = 1u << 0, FLAG_WRITE = 1u << 1, FLAG_EXEC = 1u << 2 };   /* enum as bit flags */
    unsigned perms = FLAG_READ | FLAG_WRITE;
    printf("permissions rw-: read=%d write=%d exec=%d\n", (perms & FLAG_READ) != 0, (perms & FLAG_WRITE) != 0, (perms & FLAG_EXEC) != 0);
    printf("Note: C does not stop you from assigning 42 to a Color: enums are not type-safe in C.\n");
}

int main(void)
{
    demo_union();
    demo_tagged_union();
    demo_enum();
    return 0;
}
