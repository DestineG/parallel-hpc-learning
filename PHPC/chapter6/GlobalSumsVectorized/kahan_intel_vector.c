#include <stdio.h>
#include <stdlib.h>
#include <x86intrin.h>

// 你写的函数
static double sum[4] __attribute__ ((aligned (64)));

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

   struct esum_type{
      double sum;
      double correction;
   } local;
   local.sum = 0.0;
   local.correction = 0.0;

   for (long i = 0; i < 4; i++) {
      double corrected_next_term_s = sum[i] + local.correction;
      double new_sum_s             = local.sum + local.correction;
      local.correction   = corrected_next_term_s - (new_sum_s - local.sum);
      local.sum          = new_sum_s;
   }
   return local.sum + local.correction;
}

// 普通累加
double do_normal_sum(double* var, long n) {
    double s = 0.0;
    for (long i = 0; i < n; i++) s += var[i];
    return s;
}

// 标量 Kahan 累加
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

int main(void)
{
    const long n = 1000000;  // 必须是4的倍数
    double *arr = aligned_alloc(32, sizeof(double) * n);

    // 构造测试数据：很多小数 + 一个大数
    for (long i = 0; i < n-1; i++) arr[i] = 1e-8;
    arr[n-1] = 1.0;

    double normal = do_normal_sum(arr, n);
    double kahan  = do_kahan_sum(arr, n);
    double avx    = do_kahan_sum_intel_v(arr, n);

    double exact = 1.0 + (n-1)*1e-8;

    printf("normal = %.15f\n", normal);
    printf("kahan  = %.15f\n", kahan);
    printf("avx    = %.15f\n", avx);
    printf("exact  = %.15f\n", exact);

    free(arr);
    return 0;
}
