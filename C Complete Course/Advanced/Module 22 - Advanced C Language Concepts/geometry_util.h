#ifndef GEOMETRY_UTIL_H
#define GEOMETRY_UTIL_H
/* Header organization: include guard, only declarations + types + static inline helpers.
 * Never put definitions of ordinary functions or variables here. */
#include <stddef.h>

typedef struct { double x, y; } Vec2;

double vec2_length(Vec2 v);                       /* declaration: defined in geometry_util.c (external linkage) */
extern const char *const geometry_version;         /* declaration of an object defined in ONE .c file */

/* 'static inline' in a header: every including file gets a private copy: safe and linkable. */
static inline Vec2 vec2_add(Vec2 a, Vec2 b) { return (Vec2){a.x + b.x, a.y + b.y}; }
#endif
