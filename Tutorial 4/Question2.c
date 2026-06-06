// Run with processes <= 9

#include <mpi.h>
#include <stdio.h>

int main() 
{
    int pid, np;
    MPI_Init(NULL, NULL);
    MPI_Comm_size(MPI_COMM_WORLD, &np);
    MPI_Comm_rank(MPI_COMM_WORLD, &pid);

    int send_val = pid * 2;
    int recv_array[9]; 

    // Gather all send_vals into recv_array on the root process (PID 0)
    MPI_Gather(&send_val, 1, MPI_INT, recv_array, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (pid == 0) 
    {
        printf("Root collected array: ");
        for (int i = 0; i < np; i++) 
        {
            printf("%d ", recv_array[i]);
        }
        printf("\n");
    }

    MPI_Finalize();
    return 0;
}