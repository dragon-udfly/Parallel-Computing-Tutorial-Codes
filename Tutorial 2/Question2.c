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

    int partial_sum = 0;

    if (pid == 0) 
    {
        // PID 0 adds its own rank (0) to start the sum
        partial_sum = partial_sum + pid; 
        
        MPI_Send(&partial_sum, 1, MPI_INT, 1, 50, MPI_COMM_WORLD);
        
        // PID 0 receives the final computed sum from the last process in the ring
        MPI_Recv(&partial_sum, 1, MPI_INT, np - 1, 50, MPI_COMM_WORLD, &sta);
        printf("Process %d received the final ring sum: %d \n", pid, partial_sum);
    } 
    
    if (pid != 0) 
    {
        // Receive the partial sum from the previous process
        MPI_Recv(&partial_sum, 1, MPI_INT, pid - 1, 50, MPI_COMM_WORLD, &sta);
        
        // Add own rank to the partial sum
        partial_sum = partial_sum + pid; 
        
        int next_pid = (pid + 1) % np;
        
        // Send the updated sum to the next process
        MPI_Send(&partial_sum, 1, MPI_INT, next_pid, 50, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}