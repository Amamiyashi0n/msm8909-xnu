#ifndef _CURL_STRING_WRAP_H
#define _CURL_STRING_WRAP_H
#include_next <string.h>
char *strdup(const char *s);
char *strndup(const char *s, size_t n);
char *strtok_r(char *s, const char *delim, char **saveptr);
void *memrchr(const void *s, int c, size_t n);
#endif
int strerror_r(int errnum, char *buf, size_t buflen);
