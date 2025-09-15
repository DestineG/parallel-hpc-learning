#ifndef TIMER_H_INCLUDED
#define TIMER_H_INCLUDED
#include <time.h>

void cpu_timer_start(struct timespec *tstart_cpu);
double cpu_timer_stop(struct timespec tstart_cpu);
#endif /* TIMER_H_INCLUDED */
