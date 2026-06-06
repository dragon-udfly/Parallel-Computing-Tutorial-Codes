// Run with 4 processes

#include <mpi.h>
#include <stdio.h>

int main() 
{
    int pid, np;
    MPI_Init(NULL, NULL);
    MPI_Comm_size(MPI_COMM_WORLD, &np);
    MPI_Comm_rank(MPI_COMM_WORLD, &pid);

    int A[16];
    int local_A[4];

    // a. Processor 0 initializes matrix A
    if (pid == 0) 
    {
        int temp_A[] = 
        {
            10, 4, 7, 12, 
            6, 25, 9, 15, 
            18, 11, 30, 5, 
            14, 8, 16, 22
        };

        for(int i = 0; i < 16; i++) 
        {
            A[i] = temp_A[i];
        }
    }

    // b. Distribute rows using MPI_Scatter
    MPI_Scatter(A, 4, MPI_INT, local_A, 4, MPI_INT, 0, MPI_COMM_WORLD);

    // c. Identify primary and secondary diagonal elements
    // Since pid (0 to 3) represents the row, it also acts as the column index for diagonals
    int primary_diag = local_A[pid];
    int secondary_diag = local_A[3 - pid];

    // d. Use MPI_Reduce to determine maximum elements
    int max_primary = 0;
    int max_secondary = 0;

    MPI_Reduce(&primary_diag, &max_primary, 1, MPI_INT, MPI_MAX, 0, MPI_COMM_WORLD);
    MPI_Reduce(&secondary_diag, &max_secondary, 1, MPI_INT, MPI_MAX, 0, MPI_COMM_WORLD);

    // e. Processor 0 prints both maximum values
    if (pid == 0) 
    {
        printf("Maximum primary diagonal element: %d \n", max_primary);
        printf("Maximum secondary diagonal element: %d \n", max_secondary);
    }

    MPI_Finalize();
    return 0;
}