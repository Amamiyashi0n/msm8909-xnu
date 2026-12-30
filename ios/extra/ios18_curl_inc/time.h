#ifndef _CURL_TIME_WRAP_H
#define _CURL_TIME_WRAP_H
#include_next <time.h>
#define CLOCK_REALTIME  0
#define CLOCK_MONOTONIC 6
struct timespec { long tv_sec; long tv_nsec; };
int clock_gettime(int clk_id, struct timespec *ts);
struct tm *gmtime_r(const time_t *t, struct tm *r);
struct tm *localtime_r(const time_t *t, struct tm *r);
#endif
