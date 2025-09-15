#include <stdio.h>
#include <omp.h>
#include "timer.h"

#define ARRAY_SIZE 80000000
static double a[ARRAY_SIZE], b[ARRAY_SIZE], c[ARRAY_SIZE];

void verAdd(double *a, double *b, double *c, int n) {
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        c[i] = a[i] + b[i];
    }
}

int main(){
    const int NUM_ITERATIONS = 10;  // 循环次数
    # pragma omp parallel
    {
        int tid = omp_get_thread_num();
        int nthreads = omp_get_num_threads();
        if (tid == 0) {
            printf("Number of threads: %d\n", nthreads);
        }
    }
    struct timespec tstart;
    double time_sum = 0.0;
    double total_time = 0.0;
    
    // 多次执行以获得稳定的时间测量
    for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
        // 初始化数组（并行）
        #pragma omp parallel for
        for (int i = 0; i < ARRAY_SIZE; i++) {
            a[i] = 1.0;
            b[i] = 2.0;
        }
        

        cpu_timer_start(&tstart);
        verAdd(a, b, c, ARRAY_SIZE);
        time_sum = cpu_timer_stop(tstart);
        total_time += time_sum;
    }
    
    double avg_time = total_time / NUM_ITERATIONS;
    printf("Average time over %d iterations: %f sec\n", NUM_ITERATIONS, avg_time);
    return 0;
}