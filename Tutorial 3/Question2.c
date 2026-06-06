/******************************************************************************************************************************
* Task: Compute Yi= ∑(A[i][j]×X[j]) using ONLY point-to-point communication (MPI_Send and MPI_Recv).                          *
* The master sends the whole vector X to all processes and distributes one row of the 8x8 matrix A to each of the 8 processes.*
* Processes compute a partial result, which Process 0 gathers to form vector Y. (Note: Run this program with 8 processes).    *
******************************************************************************************************************************/

#include <mpi.h>
#include <stdio.h>

int main() 
{
    int np;
    int pid;
    MPI_Init(NULL, NULL);
    MPI_Comm_size(MPI_COMM_WORLD, &np);
    MPI_Comm_rank(MPI_COMM_WORLD, &pid);
    MPI_Status sta;

    // Fixed array sizes to hold 8 elements
    int X[] = {1, 2, 3, 4, 5, 6, 7, 8};
    int local_row[8];
    int local_y = 0;

    if (pid == 0) 
    {
        // 8x8 Matrix A denoted as a 1D array of 64 elements
        int A[] = 
        {
            2, 4, 6, 8, 1, 3, 5, 7,
            1, 3, 5, 7, 2, 4, 6, 8,
            9, 11, 13, 15, 2, 4, 6, 8,
            10, 12, 14, 16, 1, 3, 5, 7,
            5, 7, 9, 11, 3, 6, 8, 2,
            6, 8, 10, 12, 4, 7, 9, 3,
            13, 15, 17, 19, 5, 8, 10, 4,
            14, 16, 18, 20, 6, 9, 11, 5
        };

        for (int i = 1; i < 8; i++) 
        {
            // Send the whole of vector X
            MPI_Send(X, 8, MPI_INT, i, 50, MPI_COMM_WORLD);
            // Distribute 1 row (8 elements) of matrix A to each process
            // In a 1D array, row i starts at index i * 8
            MPI_Send(&A[i * 8], 8, MPI_INT, i, 51, MPI_COMM_WORLD);
        }

        // Process 0 keeps row 0
        for (int i = 0; i < 8; i++) 
        {
            local_row[i] = A[i];
        }
    }

    if (pid != 0) 
    {
        // Non-master processes receive Vector X and their designated row of A
        MPI_Recv(X, 8, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
        MPI_Recv(&local_row, 8, MPI_INT, 0, 51, MPI_COMM_WORLD, &sta);
    }

    // Each process prints its received row of matrix A
    printf("Process %d received row: ", pid);
    for (int i = 0; i < 8; i++) 
    {
        printf("%d ", local_row[i]);
    }
    printf("\n");

    // Compute the dot product for the local row and vector X
    for (int i = 0; i < 8; i++) 
    {
        local_y = local_y + (local_row[i] * X[i]);
    }
    
    // Each process prints its partial result
    printf("Process %d partial result (dot product) = %d \n", pid, local_y);

    if (pid == 0) 
    {
        int Y[8];
        Y[0] = local_y; // Assign Process 0's calculation to the first element
        
        int recv_y;
        // Master collects all partial results to construct final result vector Y
        for (int i = 1; i < 8; i++) 
        {
            MPI_Recv(&recv_y, 1, MPI_INT, i, 52, MPI_COMM_WORLD, &sta);
            Y[i] = recv_y;
        }
        
        // Master prints the final result vector Y
        printf("Final result vector Y is: \n");
        for (int i = 0; i < 8; i++) 
        {
            printf("%d \n", Y[i]);
        }
    }

    if (pid != 0) 
    {
        // Non-master processes send their partial result (dot product) back to 0
        MPI_Send(&local_y, 1, MPI_INT, 0, 52, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}