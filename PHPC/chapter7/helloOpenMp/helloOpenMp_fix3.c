#include <stdio.h>
#include <omp.h>

int main() {
    # pragma omp parallel num_threads(4)
    {
        int n_threads, thread_id;
        n_threads = omp_get_num_threads();
        thread_id = omp_get_thread_num();
        // 只让某一个线程执行 可用于初始化等操作
        # pragma omp single
        {
            printf("Init with %d threads\n", n_threads);
        }
        printf("Hello from thread %d out of %d threads\n", thread_id, n_threads);
    }
    return 0;
}
