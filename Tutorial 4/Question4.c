/* ***********************************************************************************************
    Task: Calculate the Dice Coefficient using MPI_Bcast and MPI_Scatter. 
    Master broadcasts Sequence 1 to all processes and scatters Sequence 2 so each gets 8 elements. 
    All compute their local intersection and use MPI_Gather to send the counts back. 
    (Note: Run this with 4 processes).
* ***********************************************************************************************/

#include <mpi.h>
#include <stdio.h>

int main() 
{
    int pid, np;
    MPI_Init(NULL, NULL);
    MPI_Comm_size(MPI_COMM_WORLD, &np);
    MPI_Comm_rank(MPI_COMM_WORLD, &pid);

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

    int seq2[32];
    int local_seq2[8];

    if (pid == 0) 
    {
        int temp[] = 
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

        for(int i=0; i<32; i++) seq2[i] = temp[i];
    }

    // a. Master broadcasts the Whole Values of Sequence 1 to all
    MPI_Bcast(seq1, 32, MPI_INT, 0, MPI_COMM_WORLD);

    // b. Distribute (Scatter) Sequence 2 among four processes
    MPI_Scatter(seq2, 8, MPI_INT, local_seq2, 8, MPI_INT, 0, MPI_COMM_WORLD);

    // c. Each process prints the received integer values of Sequence 2
    printf("Process %d received Sequence 2 chunk: ", pid);
    for (int i = 0; i < 8; i++) 
    {
        printf("%d ", local_seq2[i]);
    }
    printf("\n");

    // d. Calculate local |A intersect B|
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
    printf("Process %d calculated local |A intersect B| = %d \n", pid, local_intersection);

    // e. Process 0 collects (Gathers) |A intersect B|
    int gathered_intersections[4];
    MPI_Gather(&local_intersection, 1, MPI_INT, gathered_intersections, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (pid == 0) 
    {
        int total_intersection = 0;
        for (int i = 0; i < 4; i++) 
        {
            total_intersection = total_intersection + gathered_intersections[i];
        }

        // Calculate the Dice Coefficient and similarity percentage
        float dice_coefficient = (2.0 * total_intersection) / (32.0 + 32.0);
        float similarity = dice_coefficient * 100.0;

        printf("Total |A intersect B| = %d \n", total_intersection);
        printf("Dice Coefficient = %f \n", dice_coefficient);
        printf("Similarity = %f percent \n", similarity);
    }

    MPI_Finalize();
    return 0;
}
