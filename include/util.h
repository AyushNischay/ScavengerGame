#ifndef UTIL_H
#define UTIL_H

#include <stddef.h>

/* Trims whitespace in place; returns pointer to start (may shift). */
char *util_trim(char *s);

/* Case-insensitive compare (ASCII). Returns 0 if equal. */
int util_stricmp(const char *a, const char *b);

/* Lowercases string in place (ASCII). */
void util_strlower(char *s);

#endif /* UTIL_H */
