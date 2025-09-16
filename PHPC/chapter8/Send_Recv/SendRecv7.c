#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc, char **argv)
{
    MPI_Init(&argc, &argv);

    int count = 10;
    double xsend[count], xrecv[count];
    for (int i = 0; i < count; i++)
    {
        xsend[i] = (double)i;
    }

    int rank, nprocs;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);
    if (nprocs % 2 == 1)
    {
        if (rank == 0)
        {
            printf("Error: Must be called with an even number of processes\n");
        }
        exit(1);
    }

    int tag = rank / 2;
    int partner_rank = (rank / 2) * 2 + (rank + 1) % 2;
    MPI_Comm comm = MPI_COMM_WORLD;


    // 此处所有进程一一配对 接收函数非阻塞说明进程一定能收到接收请求
    // 就不会存在send数据较大时等待recv导致死锁，前提是一一对应 不然可能死锁
    MPI_Request request = MPI_REQUEST_NULL;
    MPI_Irecv(xrecv, count, MPI_DOUBLE, partner_rank, tag, comm, &request);
    MPI_Send(xsend, count, MPI_DOUBLE, partner_rank, tag, comm);
    // wait函数等待非阻塞请求完成，并自动释放处理所等待的非阻塞请求的内部资源 所以不需要 MPI_Request_free
    MPI_Wait(&request, MPI_STATUS_IGNORE);

    if (rank == 0)
        printf("SendRecv successfully completed\n");

    MPI_Finalize();
    return 0;
}
