/* Second translation unit. Compiled separately into geometry_util.o, linked later. */
#include <math.h>
#include "geometry_util.h"

const char *const geometry_version = "geometry_util 1.0";   /* the one definition */
static double square(double v) { return v * v; }           /* internal linkage: invisible to other files */
double vec2_length(Vec2 v) { return sqrt(square(v.x) + square(v.y)); }
