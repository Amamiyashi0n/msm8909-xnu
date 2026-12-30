#ifndef _CURL_STDLIB_WRAP_H
#define _CURL_STDLIB_WRAP_H
#include_next <stdlib.h>
static inline int atoi(const char *s) { return (int)strtol(s, (char **)0, 10); }
#endif
