#include <stdio.h>
#include <omp.h>
#include <unistd.h>

int main(int argc, char *argv[]){
    // 共享变量
    int nthreads, thread_id;
    #pragma omp parallel num_threads(10)
    {
        nthreads = omp_get_num_threads();
        thread_id = omp_get_thread_num();

        // 故意加延迟，让其他线程有机会覆盖 thread_id
        usleep(1000 * thread_id);  

        printf("I have %d thread(s) and my thread id is %d\n", nthreads, thread_id);
    }
    return 0;
}
