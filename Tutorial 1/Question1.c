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

    int N = 400;
    int local_n = N / np;

    if (pid == 0) 
    {
        int data[400];
        // Fill the array with values 1 to N
        for (int i = 0; i < N; i++) 
        {
            data[i] = i + 1;
        }
        
        // Distribute chunks to all other processes using memory addresses
        for (int i = 1; i < np; i++) 
        {
            MPI_Send(&data[i * local_n], local_n, MPI_INT, i, 50, MPI_COMM_WORLD);
        }
        
        // Process 0 keeps its own chunk and computes its local sum
        int local_sum = 0;
        for (int i = 0; i < local_n; i++) 
        {
            local_sum = local_sum + data[i];
        }
        
        // Receive local sums from other processes and calculate global sum
        int global_sum = local_sum;
        int recv;
        for (int i = 1; i < np; i++) 
        {
            MPI_Recv(&recv, 1, MPI_INT, i, 55, MPI_COMM_WORLD, &sta);
            global_sum = global_sum + recv;
        }
        printf("The global sum of the array is %d \n", global_sum);
    }
    
    if (pid != 0) 
    {
        // Non-root processes receive their chunks into a static array
        int Recv_msg[400 / np];
        int sum = 0;
        
        MPI_Recv(Recv_msg, local_n, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
        
        // Calculate local sum
        for (int i = 0; i < local_n; i++) 
        {
            sum = sum + Recv_msg[i];
        }
        
        // Send local sum back to process 0
        MPI_Send(&sum, 1, MPI_INT, 0, 55, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}