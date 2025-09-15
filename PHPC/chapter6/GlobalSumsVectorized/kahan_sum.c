#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double do_kahan_sum(double* restrict var, long ncells)
{
   struct esum_type{
      double sum;
      double correction;
   } local;
   local.sum = 0.0;
   local.correction = 0.0;

   for (long i = 0; i < ncells; i++) {
      double corrected_next_term = var[i] + local.correction;
      double new_sum             = local.sum + local.correction;
      local.correction   = corrected_next_term - (new_sum - local.sum);
      local.sum          = new_sum;
   }

   double sum = local.sum + local.correction;
   return sum;
}

int main(void)
{
    const long n = 1000000;
    double *arr = malloc(sizeof(double) * n);

    // 构造一个容易出错的测试用例：大量很小的数 + 一个大数
    for (long i = 0; i < n-1; i++) {
        arr[i] = 1e-8;  // 很小的数
    }
    arr[n-1] = 1.0;  // 一个大数

    // 普通累加
    double normal_sum = 0.0;
    for (long i = 0; i < n; i++) {
        normal_sum += arr[i];
    }

    // Kahan 累加
    double kahan_sum = do_kahan_sum(arr, n);

    // 理论值
    double exact = 1.0 + (n-1)*1e-8;

    printf("normal_sum = %.15f\n", normal_sum);
    printf("kahan_sum  = %.15f\n", kahan_sum);
    printf("exact      = %.15f\n", exact);

    free(arr);
    return 0;
}
