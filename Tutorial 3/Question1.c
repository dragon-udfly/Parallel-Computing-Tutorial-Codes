/**************************************************************************************************************************
* Task: Calculate the similarity between two sets of 32 integer values using the Dice Coefficient.                        *
* Sequence 1 is sent in its entirety to all 4 processes, while Sequence 2 is split into chunks of 8 integers.             *
* Processes calculate the intersection between their chunk and Sequence 1,                                                *
* then Process 0 collects the total intersection size to calculate the final Dice Coefficient and similarity percentage.  *
* Note: Run this program with 4 processes.                                                                                *
**************************************************************************************************************************/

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

    // Sequence 1 (Set A) has 32 elements
    int seq1[] = 
    {
        45, 41, 92, 79, 
        11, 83, 97, 91, 
        98, 67, 53, 34, 
        68, 72, 76, 12, 
        78, 59, 64, 6, 
        89, 62, 26, 23, 
        17, 35, 36, 18, 
        25, 55, 43, 56
    };
    int local_seq2[8];

    if (pid == 0) 
    {
        // Sequence 2 (Set B) has 32 elements
        int seq2[] = 
        {
            5, 18, 96, 63, 
            23, 10, 42, 34, 
            58, 84, 35, 61, 
            51, 41, 1, 13, 
            45, 22, 53, 44, 
            56, 96, 62, 71, 
            67, 72, 78, 46, 
            83, 91, 97, 98
        };

        for (int i = 1; i < 4; i++) 
        {
            // Master sends the whole Sequence 1 to all other processes
            MPI_Send(seq1, 32, MPI_INT, i, 50, MPI_COMM_WORLD);
            // Distribute 8 values of Sequence 2 to each process using memory address
            MPI_Send(&seq2[i * 8], 8, MPI_INT, i, 51, MPI_COMM_WORLD);
        }

        // Process 0 keeps its own chunk of 8 integer values
        for (int i = 0; i < 8; i++) 
        {
            local_seq2[i] = seq2[i];
        }
    }

    if (pid != 0) 
    {
        // Non-master processes receive Sequence 1 and their chunk of Sequence 2
        MPI_Recv(seq1, 32, MPI_INT, 0, 50, MPI_COMM_WORLD, &sta);
        MPI_Recv(local_seq2, 8, MPI_INT, 0, 51, MPI_COMM_WORLD, &sta);
    }

    // Each process prints its received values of Sequence 2
    printf("Process %d received Sequence 2: ", pid);
    for (int i = 0; i < 8; i++) 
    {
        printf("%d ", local_seq2[i]);
    }
    printf("\n");

    // Calculate local |A intersect B|
    int local_intersection = 0;
    for (int i = 0; i < 8; i++) 
    {
        for (int j = 0; j < 32; j++) 
        {
            if (local_seq2[i] == seq1[j]) 
            {
                local_intersection = local_intersection + 1;
                break; 
            }
        }
    }

    // Print local intersection
    printf("Process %d calculated local |A intersect B| = %d \n", pid, local_intersection);

    if (pid == 0) 
    {
        int total_intersection = local_intersection;
        int recv_intersection;
        
        // Master collects all local intersections
        for (int i = 1; i < 4; i++) 
        {
            MPI_Recv(&recv_intersection, 1, MPI_INT, i, 52, MPI_COMM_WORLD, &sta);
            total_intersection = total_intersection + recv_intersection;
        }
        
        // Calculate the Dice Coefficient and similarity
        float dice_coefficient = (2.0 * total_intersection) / (32.0 + 32.0);
        float similarity = dice_coefficient * 100.0;
        
        printf("Total |A intersect B| = %d \n", total_intersection);
        printf("Dice Coefficient = %f \n", dice_coefficient);
        printf("Similarity between sets = %f percent \n", similarity);
    }

    if (pid != 0) 
    {
        // Non-master processes send their partial intersection count back to 0
        MPI_Send(&local_intersection, 1, MPI_INT, 0, 52, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}
