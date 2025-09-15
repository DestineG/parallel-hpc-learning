#include <stdio.h>
#include <omp.h>
#include <unistd.h>

int main(int argc, char *argv[]){
    #pragma omp parallel num_threads(10)
    {
        // 私有变量
        int nthreads, thread_id;
        nthreads = omp_get_num_threads();
        thread_id = omp_get_thread_num();

        // 加延迟，控制变量法与fix1对比
        usleep(1000 * thread_id);  

        printf("I have %d thread(s) and my thread id is %d\n", nthreads, thread_id);
    }
    return 0;
}
