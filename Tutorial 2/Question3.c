/**************************************************************************************************************
* Task: PID 0 has an array of 6 values and sends elements [1..5] to processes 1-5                             *
* P2 sends to P1 (which adds them), P5 sends to P4 (adds them), P4 sends sum to P3 (adds them).               *
* Finally, P1 and P3 send partial sums to P0, which calculates and prints the total sum                       *
* (Note: Run this exactly with 6 processes).                                                                  *
**************************************************************************************************************/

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

    if (pid == 0) 
    {
        // Array of 6 numbers
        int arr[] = {10, 20, 30, 40, 50, 60};
        
        // Send elements 1 to 5 to processes 1 to 5
        for (int i = 1; i < 6; i++) 
        {
            MPI_Send(&arr[i], 1, MPI_INT, i, 50, MPI_COMM_WORLD);
        }
        
        int p1_sum;
        int p3_sum;
        
        // Receive the partial sums from P1 and P3
        MPI_Recv(&p1_sum, 1, MPI_INT, 1, 55, MPI_COMM_WORLD, &sta);
        MPI_Recv(&p3_sum, 1, MPI_INT, 3, 55, MPI_COMM_WORLD, &sta);
        
        // Add everything including P0's own element (arr) and print final total
        int total_sum = arr[0] + p1_sum + p3_sum;
        printf("Process 0 calculated final total sum: %d \n", total_sum);
    }
    
    if (pid == 1) 
    {
        int my_val;
        int p2_val;
        MPI_Recv(&my_val, 1, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
        
        // P1 receives from P2
        MPI_Recv(&p2_val, 1, MPI_INT, 2, 60, MPI_COMM_WORLD, &sta);
        
        int my_sum = my_val + p2_val;
        // P1 sends its sum to P0
        MPI_Send(&my_sum, 1, MPI_INT, 0, 55, MPI_COMM_WORLD);
    }
    
    if (pid == 2) 
    {
        int my_val;
        MPI_Recv(&my_val, 1, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
        
        // P2 sends its value to P1
        MPI_Send(&my_val, 1, MPI_INT, 1, 60, MPI_COMM_WORLD);
    }
    
    if (pid == 3) 
    {
        int my_val;
        int p4_sum;
        MPI_Recv(&my_val, 1, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
        
        // P3 receives sum from P4
        MPI_Recv(&p4_sum, 1, MPI_INT, 4, 65, MPI_COMM_WORLD, &sta);
        
        int my_sum = my_val + p4_sum;
        // P3 sends its final partial sum to P0
        MPI_Send(&my_sum, 1, MPI_INT, 0, 55, MPI_COMM_WORLD);
    }
    
    if (pid == 4) 
    {
        int my_val;
        int p5_val;
        MPI_Recv(&my_val, 1, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
        
        // P4 receives from P5
        MPI_Recv(&p5_val, 1, MPI_INT, 5, 70, MPI_COMM_WORLD, &sta);
        
        int my_sum = my_val + p5_val;
        // P4 sends its sum to P3
        MPI_Send(&my_sum, 1, MPI_INT, 3, 65, MPI_COMM_WORLD);
    }
    
    if (pid == 5) 
    {
        int my_val;
        MPI_Recv(&my_val, 1, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
        
        // P5 sends its value to P4
        MPI_Send(&my_val, 1, MPI_INT, 4, 70, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}