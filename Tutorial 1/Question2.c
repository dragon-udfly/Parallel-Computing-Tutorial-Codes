#include <mpi.h>
#include <stdio.h>
#include <stdlib.h> 
#include <time.h>   

int main() 
{
    int np;
    int pid;
    MPI_Init(NULL, NULL);
    MPI_Comm_size(MPI_COMM_WORLD, &np);
    MPI_Comm_rank(MPI_COMM_WORLD, &pid);
    MPI_Status sta;

    int N = 400;
    int local_n = N / np;

    if (pid == 0) 
    {
        int data[400];
        srand(time(NULL)); // Proper seed for random numbers
        
        // Fill array with random values
        for (int i = 0; i < N; i++) 
        {
            data[i] = rand() % 10000; 
        }
        
        // Distribute chunks to other processes
        for (int i = 1; i < np; i++) 
        {
            MPI_Send(&data[i * local_n], local_n, MPI_INT, i, 50, MPI_COMM_WORLD);
        }
        
        // Find local maximum for process 0
        int local_max = 0;
        for (int i = 0; i < local_n; i++) 
        {
            if (data[i] > local_max) {
                local_max = data[i];
            }
        }
        
        // Receive max from others and find global max
        int global_max = local_max;
        int recv_max;
        for (int i = 1; i < np; i++) 
        {
            MPI_Recv(&recv_max, 1, MPI_INT, i, 55, MPI_COMM_WORLD, &sta);
            if (recv_max > global_max) 
            {
                global_max = recv_max;
            }
        }
        printf("The global maximum number in the array is %d \n", global_max);
    }
    
    if (pid != 0) 
    {
        int Recv_msg[400 / np];
        int local_max = 0;
        
        MPI_Recv(Recv_msg, local_n, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
        
        // Find local maximum
        for (int i = 0; i < local_n; i++) 
        {
            if (Recv_msg[i] > local_max) 
            {
                local_max = Recv_msg[i];
            }
        }
        
        MPI_Send(&local_max, 1, MPI_INT, 0, 55, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}