/* ***************************************************************************************************************************
Task: Master creates an array of 32 values and scatters it among 4 processes. 
Each process computes the sum of its received values, and the Master gathers these local sums to compute the total summation. 
(Note: Run this with 4 processes)
* ****************************************************************************************************************************/

#include <mpi.h>
#include <stdio.h>

int main() 
{
    int pid, np;
    MPI_Init(NULL, NULL);
    MPI_Comm_size(MPI_COMM_WORLD, &np);
    MPI_Comm_rank(MPI_COMM_WORLD, &pid);

    int send_data[32];
    int recv_data[8];
    int local_sum = 0;
    int gathered_sums[4];

    // Master initializes the array with values 1 to 32
    if (pid == 0) 
    {
        for (int i = 0; i < 32; i++) 
        {
            send_data[i] = i + 1;
        }
    }

    // Scatter the 32 elements so each of the 4 processes gets 8 elements
    MPI_Scatter(send_data, 8, MPI_INT, recv_data, 8, MPI_INT, 0, MPI_COMM_WORLD);

    // Each process prints its received values and calculates the local sum
    printf("Process %d received: ", pid);
    for (int i = 0; i < 8; i++) 
    {
        printf("%d ", recv_data[i]);
        local_sum = local_sum + recv_data[i];
    }
    printf("\n");
    printf("Process %d local summation: %d\n", pid, local_sum);

    // Gather the local sums back to the master process
    MPI_Gather(&local_sum, 1, MPI_INT, gathered_sums, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Master calculates and prints the total summation
    if (pid == 0) 
    {
        int total_sum = 0;
        for (int i = 0; i < 4; i++) 
        {
            total_sum = total_sum + gathered_sums[i];
        }
        printf("Master calculated total summation: %d\n", total_sum);
    }

    MPI_Finalize();
    return 0;
}
