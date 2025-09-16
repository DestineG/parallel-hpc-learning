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
    // partner此种算法能保证 tag=tank/2 时自身与partner的tag相同 以便接收对方的消息
    int partner_rank = (rank / 2) * 2 + (rank + 1) % 2;
    MPI_Comm comm = MPI_COMM_WORLD;

    // 此函数会阻塞接收 所有进程都会被挂起
    // tag 用于标记该次调用能够接收的消息类型
    // comm 用于标记该次调用发往的通信组或者接收所在的通信组
    // MPI_STATUS_IGNORE 表示不用返回交流的状态 只关注结果 如果需要状态则传递 MPI_Status 指针进行接收
    MPI_Recv(xrecv, count, MPI_DOUBLE, partner_rank, tag, comm, MPI_STATUS_IGNORE);
    MPI_Send(xsend, count, MPI_DOUBLE, partner_rank, tag, comm);

    if (rank == 0)
        printf("SendRecv successfully completed\n");

    MPI_Finalize();
    return 0;
}
