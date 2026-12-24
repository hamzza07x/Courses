#ifndef LIBGREET_H
#define LIBGREET_H
/** @file libgreet.h
 *  @brief Tiny example library used to demonstrate static and shared linking.
 *  Public API only; implementation details stay in libgreet.c.
 */
#include <stddef.h>

#define LIBGREET_VERSION_MAJOR 1
#define LIBGREET_VERSION_MINOR 2

/** Write "Hello, <name>!" into buf.
 *  @param name  NUL-terminated name (must not be NULL)
 *  @param buf   output buffer
 *  @param size  capacity of buf in bytes
 *  @return number of characters the full message needs (excluding NUL); output is truncated if the result >= size, or -1 on bad arguments
 */
int greet(const char *name, char *buf, size_t size);

/** @return a static string such as "libgreet 1.2". Do not free. */
const char *greet_version(void);
#endif
