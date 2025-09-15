#include <stdio.h>
#include <omp.h>

int main() {
    int n_threads, thread_id;
    n_threads = omp_get_max_threads();
    thread_id = omp_get_thread_num();
    printf("Hello from thread %d out of %d threads\n", thread_id, n_threads);
    return 0;
}