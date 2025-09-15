#include <stdio.h>
#include <omp.h>
#include "timer.h"

// large enough to force into main memory
#define ARRAY_SIZE 80000000
static double a[ARRAY_SIZE], b[ARRAY_SIZE], c[ARRAY_SIZE];

void verAdd(double *a, double *b, double *c, int n) {
   #pragma omp for
   for (int i = 0; i < n; i++) {
       c[i] = a[i] + b[i];
   }
}

int main(int argc, char *argv[]){
   const int NUM_ITERATIONS = 10;  // 循环次数
   #pragma omp parallel
   {
      if (omp_get_thread_num() == 0)
         printf("Running with %d thread(s)\n",omp_get_num_threads());
   }

   struct timespec tstart;
   double time_sum = 0.0;
   double total_time = 0.0;

   // 多次执行以获得稳定的时间测量
   for (int iter = 0; iter < NUM_ITERATIONS; iter++) {
      #pragma omp parallel
      {
         #pragma omp for
               for (int i=0; i<ARRAY_SIZE; i++) {
                  a[i] = 1.0;
                  b[i] = 2.0;
               }

         if (omp_get_thread_num() == 0) {
            cpu_timer_start(&tstart); // 只在主线程中开始计时
         }
         // 函数中并行区域保证所有线程同时退出函数，所以可用主线程进行计时
         verAdd(a, b, c, ARRAY_SIZE);
         if (omp_get_thread_num() == 0) {
            time_sum = cpu_timer_stop(tstart); // 只在主线程中停止计时
            total_time += time_sum;
         }
      }
   }

   double avg_time = total_time / NUM_ITERATIONS;
   printf("Average time over %d iterations: %lf msecs\n", NUM_ITERATIONS, avg_time);
}
