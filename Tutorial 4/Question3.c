/* ***********************************************************************************************************************
    Task: Distribute an array using MPI_Scatter. 
    Each process computes the square of its assigned number, and the results are collected by the root using MPI_Gather. 
    (Note: Run this with 4 processes)
* ***********************************************************************************************************************/

#include <mpi.h>
#include <stdio.h>

int main() {
    int pid, np;
    MPI_Init(NULL, NULL);
    MPI_Comm_size(MPI_COMM_WORLD, &np);
    MPI_Comm_rank(MPI_COMM_WORLD, &pid);

    int send_arr[4] = {5, 10, 15, 20}; // Initial array for 4 processes
    int recv_val;
    int squared_val;
    int gather_arr[4];

    // Scatter 1 element of the array to each process
    MPI_Scatter(send_arr, 1, MPI_INT, &recv_val, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Compute square
    squared_val = recv_val * recv_val;
    printf("Process %d received %d and squared it to get %d\n", pid, recv_val, squared_val);

    // Gather squared results back to the root process
    MPI_Gather(&squared_val, 1, MPI_INT, gather_arr, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (pid == 0) {
        printf("Gathered squared array on Master: ");
        for (int i = 0; i < np; i++) {
            printf("%d ", gather_arr[i]);
        }
        printf("\n");
    }

    MPI_Finalize();
    return 0;
}