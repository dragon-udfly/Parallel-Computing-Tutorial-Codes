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

    int N = 16; 
    int local_n = N / np;
    int local_arr[16] = {0};

    if (pid == 0) 
    {
        int data[] = {15, 3, 9, 8, 2, 10, 1, 14, 12, 5, 7, 6, 11, 4, 13, 0};
        
        // Distribute chunks to other processes
        for (int i = 1; i < np; i++) 
        {
            MPI_Send(&data[i * local_n], local_n, MPI_INT, i, 50, MPI_COMM_WORLD);
        }
        
        // Process 0 keeps its own chunk
        for (int i = 0; i < local_n; i++) 
        {
            local_arr[i] = data[i];
        }
    }
    
    if (pid != 0) 
    {
        MPI_Recv(local_arr, local_n, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
    }

    // Simple sorting method for local chunks to keep syntax simple
    for (int i = 0; i < local_n - 1; i++) 
    {
        for (int j = 0; j < local_n - i - 1; j++) 
        {
            if (local_arr[j] > local_arr[j + 1]) 
            {
                int temp = local_arr[j];
                local_arr[j] = local_arr[j + 1];
                local_arr[j + 1] = temp;
            }
        }
    }

    // Tree-based parallel merge
    int step = 1;
    int current_size = local_n;
    
    while (step < np) 
    {
        if (pid % (2 * step) == 0) 
        {
            // Receiver process
            int sender = pid + step;
            if (sender < np) 
            {
                int recv_arr[16];
                MPI_Recv(recv_arr, current_size, MPI_INT, sender, 55, MPI_COMM_WORLD, &sta);
                
                int merged_arr[16];
                int i = 0, j = 0, k = 0;
                
                // Merge local array with received array
                while (i < current_size && j < current_size) 
                {
                    if (local_arr[i] < recv_arr[j]) 
                    {
                        merged_arr[k] = local_arr[i];
                        i++;
                    } else 
                    {
                        merged_arr[k] = recv_arr[j];
                        j++;
                    }
                    k++;
                }

                while (i < current_size) 
                {
                    merged_arr[k] = local_arr[i];
                    i++; k++;
                }

                while (j < current_size) 
                {
                    merged_arr[k] = recv_arr[j];
                    j++; k++;
                }
                
                // Copy merged array back to local array
                current_size = current_size * 2;
                for (int m = 0; m < current_size; m++) 
                {
                    local_arr[m] = merged_arr[m];
                }
            }
        } else 
        {
            // Sender process
            int receiver = pid - step;
            MPI_Send(local_arr, current_size, MPI_INT, receiver, 55, MPI_COMM_WORLD);
            break; // Exit merge loop after sending
        }
        step = step * 2;
    }

    // Rank 0 prints the fully sorted array
    if (pid == 0) 
    {
        printf("Sorted Array is: \n");
        for (int i = 0; i < N; i++) 
        {
            printf("%d ", local_arr[i]);
        }
        printf("\n");
    }

    MPI_Finalize();
    return 0;
}