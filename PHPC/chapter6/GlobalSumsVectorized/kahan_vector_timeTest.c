#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <x86intrin.h>

// ======================== 时间测量辅助函数 ========================
double wall_time() {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec * 1e-9;
}

// ======================== 标量普通累加 ========================
double do_normal_sum(double* var, long n) {
    double s = 0.0;
    for (long i = 0; i < n; i++) s += var[i];
    return s;
}

// ======================== 标量 Kahan 累加 ========================
double do_kahan_sum(double* var, long n) {
    double sum = 0.0, c = 0.0;
    for (long i = 0; i < n; i++) {
        double y = var[i] - c;
        double t = sum + y;
        c = (t - sum) - y;
        sum = t;
    }
    return sum;
}

// ======================== GCC vector extension 版 ========================
static double sum[4] __attribute__ ((aligned (64)));

double do_kahan_sum_gcc_v(double* restrict var, long ncells)
{
   typedef double vec4d __attribute__ ((vector_size(4 * sizeof(double))));

   vec4d local_sum = {0.0};
   vec4d local_correction = {0.0};

   for (long i = 0; i < ncells; i+=4) {
       vec4d var_v = *(vec4d *)&var[i];
       vec4d corrected_next_term = var_v + local_correction;
       vec4d new_sum = local_sum + local_correction;
       local_correction = corrected_next_term - (new_sum - local_sum);
       local_sum = new_sum;
   }

   vec4d sum_v = local_correction + local_sum;
   *(vec4d *)sum = sum_v;

   struct esum_type {
      double sum;
      double correction;
   } local = {0.0, 0.0};

   for (long i = 0; i < 4; i++) {
      double corrected_next_term_s = sum[i] + local.correction;
      double new_sum_s             = local.sum + local.correction;
      local.correction   = corrected_next_term_s - (new_sum_s - local.sum);
      local.sum          = new_sum_s;
   }
   return local.sum + local.correction;
}

// ======================== AVX intrinsics 版 ========================
double do_kahan_sum_intel_v(double* restrict var, long ncells)
{
   double const zero = 0.0;
   __m256d local_sum = _mm256_broadcast_sd(&zero);
   __m256d local_correction = _mm256_broadcast_sd(&zero);

   for (long i = 0; i < ncells; i+=4) {
       __m256d var_v = _mm256_load_pd(&var[i]);
       __m256d corrected_next_term = var_v + local_correction;
       __m256d new_sum = local_sum + local_correction;
       local_correction = corrected_next_term - (new_sum - local_sum);
       local_sum = new_sum;
   }

   __m256d sum_v = local_correction + local_sum;
   _mm256_store_pd(sum, sum_v);

   struct esum_type {
      double sum;
      double correction;
   } local = {0.0, 0.0};

   for (long i = 0; i < 4; i++) {
      double corrected_next_term_s = sum[i] + local.correction;
      double new_sum_s             = local.sum + local.correction;
      local.correction   = corrected_next_term_s - (new_sum_s - local.sum);
      local.sum          = new_sum_s;
   }
   return local.sum + local.correction;
}

// ======================== 主函数测试 ========================
int main(void)
{
    const long n = 1000;  // 必须是 4 的倍数
    const int repeat = 10;   // 每个方法重复次数
    double *arr = aligned_alloc(32, sizeof(double) * n);

    for (long i = 0; i < n-1; i++) arr[i] = 1e-8;
    arr[n-1] = 1.0;

    double exact = 1.0 + (n-1)*1e-8;

    // ---- normal ----
    double t0 = wall_time();
    double normal = 0.0;
    for (int r=0; r<repeat; r++) normal = do_normal_sum(arr, n);
    double t1 = wall_time();
    printf("normal = %.15f (avg %.6f s)\n", normal, (t1-t0)/repeat);

    // ---- kahan ----
    t0 = wall_time();
    double kahan = 0.0;
    for (int r=0; r<repeat; r++) kahan = do_kahan_sum(arr, n);
    t1 = wall_time();
    printf("kahan  = %.15f (avg %.6f s)\n", kahan, (t1-t0)/repeat);

    // ---- avx ----
    t0 = wall_time();
    double avx = 0.0;
    for (int r=0; r<repeat; r++) avx = do_kahan_sum_intel_v(arr, n);
    t1 = wall_time();
    printf("avx    = %.15f (avg %.6f s)\n", avx, (t1-t0)/repeat);

    // ---- gcc-v ----
    t0 = wall_time();
    double gccv = 0.0;
    for (int r=0; r<repeat; r++) gccv = do_kahan_sum_gcc_v(arr, n);
    t1 = wall_time();
    printf("gcc-v  = %.15f (avg %.6f s)\n", gccv, (t1-t0)/repeat);

    printf("exact  = %.15f\n", exact);

    free(arr);
    return 0;
}
