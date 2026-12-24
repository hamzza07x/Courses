#include "libgreet.h"
#include <stdio.h>

int greet(const char *name, char *buf, size_t size)
{
    if (!name || !buf || size == 0) return -1;
    return snprintf(buf, size, "Hello, %s!", name);
}

const char *greet_version(void)
{
#define STR_(x) #x
#define STR(x) STR_(x)
    return "libgreet " STR(LIBGREET_VERSION_MAJOR) "." STR(LIBGREET_VERSION_MINOR);
}
