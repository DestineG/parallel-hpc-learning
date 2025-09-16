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

    // 交换次序 Send函数分情况阻塞
    // 若数据量较小 则会被直接缓存到接收端预先分配的缓冲区 Send不阻塞 数据只需要等待目标进程调用Recv即可
    // 若数据量较大 则会发生Send阻塞 直到收到目标进程发送的Recv(此时双方会商议缓冲区大小)
    MPI_Send(xsend, count, MPI_DOUBLE, partner_rank, tag, comm);
    MPI_Recv(xrecv, count, MPI_DOUBLE, partner_rank, tag, comm, MPI_STATUS_IGNORE);

    if (rank == 0)
        printf("SendRecv successfully completed\n");

    MPI_Finalize();
    return 0;
}
