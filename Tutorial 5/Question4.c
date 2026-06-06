// Run using 4 processes

#include <mpi.h>
#include <stdio.h>

int main() 
{
    int pid, np;
    MPI_Init(NULL, NULL);
    MPI_Comm_size(MPI_COMM_WORLD, &np);
    MPI_Comm_rank(MPI_COMM_WORLD, &pid);

    int A[16], B[16];
    int local_A[4];

    // a. Processor 0 initializes matrix A
    if (pid == 0) 
    {
        int temp_A[] = 
        {
            12, 5, 18, 9, 
            27, 14, 3, 20, 
            8, 31, 16, 11, 
            25, 7, 22, 4
        };

        for(int i = 0; i < 16; i++) 
        {
            A[i] = temp_A[i];
        }
    }

    // b. Distribute rows using MPI_Scatter
    MPI_Scatter(A, 4, MPI_INT, local_A, 4, MPI_INT, 0, MPI_COMM_WORLD);

    // c. Sort assigned row in ascending order (using simple bubble sort)
    for (int i = 0; i < 4 - 1; i++) 
    {
        for (int j = 0; j < 4 - i - 1; j++) 
        {
            if (local_A[j] > local_A[j + 1]) 
            {
                int temp = local_A[j];
                local_A[j] = local_A[j + 1];
                local_A[j + 1] = temp;
            }
        }
    }

    // d. Use MPI_Gather to collect the sorted rows into Matrix B
    MPI_Gather(local_A, 4, MPI_INT, B, 4, MPI_INT, 0, MPI_COMM_WORLD);

    // e. Use MPI_Reduce to determine the maximum element
    // Since the row is sorted ascending, the max of the local row is the last element
    int local_max = local_A[3];
    int global_max = 0;

    MPI_Reduce(&local_max, &global_max, 1, MPI_INT, MPI_MAX, 0, MPI_COMM_WORLD);

    // f. Processor 0 displays the sorted matrix and maximum element
    if (pid == 0) 
    {
        printf("Sorted matrix B is:\n");
        for (int i = 0; i < 16; i++) 
        {
            printf("%d ", B[i]);
            if ((i + 1) % 4 == 0) printf("\n");
        }
        printf("Maximum matrix element: %d \n", global_max);
    }

    MPI_Finalize();
    return 0;
}