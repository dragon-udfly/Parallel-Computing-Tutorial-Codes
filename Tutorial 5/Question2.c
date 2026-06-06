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
            2, 5, 8, 11, 
            14, 17, 20, 23, 
            26, 29, 32, 35, 
            38, 41, 44, 47
        };

        for(int i = 0; i < 16; i++) 
        {
            A[i] = temp_A[i];
        }
    }

    // b. Distribute rows using MPI_Scatter
    MPI_Scatter(A, 4, MPI_INT, local_A, 4, MPI_INT, 0, MPI_COMM_WORLD);

    // c. Count the number of even elements in its row
    int local_even_count = 0;
    for (int i = 0; i < 4; i++) 
    {
        if (local_A[i] % 2 == 0) 
        {
            local_even_count = local_even_count + 1;
        }
    }

    // d. Use MPI_Gather to collect local even counts
    int gathered_counts[4];
    MPI_Gather(&local_even_count, 1, MPI_INT, gathered_counts, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // e. Use MPI_Reduce to calculate total even elements
    int total_even_count = 0;
    MPI_Reduce(&local_even_count, &total_even_count, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    // f. Processor 0 displays local counts and total count
    if (pid == 0) 
    {
        printf("Local even counts collected: ");
        for (int i = 0; i < 4; i++) 
        {
            printf("%d ", gathered_counts[i]);
        }
        printf("\n");
        printf("Total even count: %d \n", total_even_count);
    }

    MPI_Finalize();
    return 0;
}
