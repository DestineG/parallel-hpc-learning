#include <stdio.h>
#include <omp.h>

int main() {
    # pragma omp parallel num_threads(4)
    {
        int n_threads, thread_id;
        n_threads = omp_get_num_threads();
        thread_id = omp_get_thread_num();
        // 只让主线程执行一次 gcc 8不支持 masked于是改用master
        # pragma omp master
        {
            printf("Init with %d threads\n", n_threads);
        }
        printf("Hello from thread %d out of %d threads\n", thread_id, n_threads);
    }
    return 0;
}
