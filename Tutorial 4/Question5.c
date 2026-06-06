/************************************************************************************************************************************
* Task: Calculate the dot product using MPI_Bcast (for Vector X) and MPI_Scatter (for 1D array representations of Matrix A rows).   *
* The Master collects all results into Vector Y using MPI_Gather.                                                                   *
* (Note: Run this with 8 processes).                                                                                                *
************************************************************************************************************************************/

#include <mpi.h>
#include <stdio.h>

int main() 
{
    int pid, np;
    MPI_Init(NULL, NULL);
    MPI_Comm_size(MPI_COMM_WORLD, &np);
    MPI_Comm_rank(MPI_COMM_WORLD, &pid);

    int X[8];
    int A[64];
    int local_y = 0;
    int local_row[8];
    int Y[8];

    // Master process sets up the Matrix and Vector
    if (pid == 0) 
    {
        int temp_X[] = {1, 2, 3, 4, 5, 6, 7, 8};
        for(int i=0; i<8; i++)
        {
            X[i] = temp_X[i];
        }
            
        int temp_A[] = 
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

        for(int i=0; i<64; i++)
        {
             A[i] = temp_A[i];
        }
    }

    // a. Broadcast the whole of vector X to all processes
    MPI_Bcast(X, 8, MPI_INT, 0, MPI_COMM_WORLD);

    // b. Distribute (Scatter) the rows of matrix A (1D array representation)
    MPI_Scatter(A, 8, MPI_INT, local_row, 8, MPI_INT, 0, MPI_COMM_WORLD);

    // c. Each process prints the received row of matrix A
    printf("Process %d received row: ", pid);
    for (int i = 0; i < 8; i++) 
    {
        printf("%d ", local_row[i]);
    }
    printf("\n");

    // d. Compute partial result (dot product of row and vector)
    for (int i = 0; i < 8; i++) 
    {
        local_y = local_y + (local_row[i] * X[i]);
    }
    printf("Process %d computed partial result: %d \n", pid, local_y);

    // e. Process 0 collects (Gathers) all partial results to form vector Y
    MPI_Gather(&local_y, 1, MPI_INT, Y, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // f. Process 0 prints the final result vector Y
    if (pid == 0) 
    {
        printf("Final result vector Y is: \n");
        for (int i = 0; i < 8; i++) 
        {
            printf("%d \n", Y[i]);
        }
    }

    MPI_Finalize();
    return 0;
}