// Run using 4 processes

#include <mpi.h>
#include <stdio.h>

int main() 
{
    int pid, np;
    MPI_Init(NULL, NULL);
    MPI_Comm_size(MPI_COMM_WORLD, &np);
    MPI_Comm_rank(MPI_COMM_WORLD, &pid);

    int A[16], B[16], C[16];
    int local_A[4], local_B[4], local_C[4];

    // a. Processor 0 initializes matrices A and B
    if (pid == 0) 
    {
        int temp_A[] = 
        {
            25, 18, 12, 30, 
            14, 28, 20, 16, 
            35, 22, 10, 27, 
            19, 24, 32, 15
        };

        int temp_B[] = 
        {
            5, 8, 2, 10, 
            4, 6, 12, 1, 
            15, 7, 3, 9, 
            8, 14, 11, 5
        };

        for(int i = 0; i < 16; i++) 
        {
            A[i] = temp_A[i];
            B[i] = temp_B[i];
        }
    }

    // b. Distribute one row of both matrices using MPI_Scatter
    MPI_Scatter(A, 4, MPI_INT, local_A, 4, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Scatter(B, 4, MPI_INT, local_B, 4, MPI_INT, 0, MPI_COMM_WORLD);

    int local_sum = 0;
    
    // c. Each processor subtracts the corresponding row elements
    for (int i = 0; i < 4; i++) 
    {
        local_C[i] = local_A[i] - local_B[i];
        local_sum = local_sum + local_C[i]; 
    }

    // d. Use MPI_Gather to collect the resulting rows into Matrix C
    MPI_Gather(local_C, 4, MPI_INT, C, 4, MPI_INT, 0, MPI_COMM_WORLD);

    // e. Use MPI_Reduce to find the sum of all elements in Matrix C
    int total_sum = 0;
    MPI_Reduce(&local_sum, &total_sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    // f. Processor 0 prints results
    if (pid == 0) 
    {
        printf("Final subtraction matrix C is:\n");
        for (int i = 0; i < 16; i++) 
        {
            printf("%d ", C[i]);
            if ((i + 1) % 4 == 0) printf("\n");
        }
        printf("Total sum of elements: %d \n", total_sum);
    }

    MPI_Finalize();
    return 0;
}