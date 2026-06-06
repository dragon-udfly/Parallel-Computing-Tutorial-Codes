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

    int value;

    if (pid == 0) 
    {
        value = 100; // The integer value initiated by PID 0
        
        // PID 0 sends the value to PID 1
        MPI_Send(&value, 1, MPI_INT, 1, 50, MPI_COMM_WORLD);
        printf("Process %d sent value %d to process 1 \n", pid, value);

        // PID 0 waits to receive the value back from the last process
        MPI_Recv(&value, 1, MPI_INT, np - 1, 50, MPI_COMM_WORLD, &sta);
        printf("Process %d received value %d from process %d, ring complete! \n", pid, value, np - 1);
    } 
    
    if (pid != 0) 
    {
        // Every other process receives from the previous process
        MPI_Recv(&value, 1, MPI_INT, pid - 1, 50, MPI_COMM_WORLD, &sta);
        printf("Process %d received value %d from process %d \n", pid, value, pid - 1);

        // Determine the next process in the ring
        int next_pid = (pid + 1) % np;
        
        // Send the received value to the next process
        MPI_Send(&value, 1, MPI_INT, next_pid, 50, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}
