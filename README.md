# Message Passing Interface (MPI) Practical Suite

This repository contains a comprehensive suite of C programs implementing Parallel Computing concepts using the Message Passing Interface (MPI). It progresses from foundational point-to-point communication and network topologies to advanced collective operations. By implementing real-world tasks—such as parallel merge sorting, matrix operations, and Dice Coefficient calculations—the repository demonstrates secure, memory-safe execution of distributed memory architectures and parallel algorithms.

## Contents

### Tutorial 01: Point-to-Point Communication

* **Array Operations:** Distributing 1D arrays to calculate global summations and maximum values [Tutorial 01, Question1.c & Question2.c].
* **Sorting:** Parallel merge-sort implementation using a recursive tree-style exchange [Tutorial 01, Question3.c].

### Tutorial 02: Network Topologies

* **Ring Topology:** Sequential point-to-point communication where each process forwards values in a closed loop [Tutorial 02, Question1.c & Question2.c].
* **Tree Topology:** Hierarchical data aggregation and summation across connected nodes [Tutorial 02, Question3.c].

### Tutorial 03: Advanced Point-to-Point

* **Set Similarity:** Calculating the Dice Coefficient between two large integer sets [Tutorial 03, Question1.c].
* **Linear Algebra:** Parallel matrix-vector multiplication distributing rows via `MPI_Send` and `MPI_Recv` [Tutorial 03, Question2.c].

### Tutorial 04: Collective Communication

* **Core Collectives:** Utilizing `MPI_Bcast`, `MPI_Scatter`, `MPI_Gather`, and `MPI_Reduce` [Tutorial 04, Question1.c, Question2.c & Question3.c].
* **Applied Collectives:** Re-implementing Dice Coefficient and Matrix-Vector multiplication using optimized collective methods instead of manual point-to-point [Tutorial 04, Question4.c & Question5.c].

### Tutorial 05: Matrix Operations

* **Matrix Subtraction:** Parallel calculation and summation of resulting elements [Tutorial 05, Question1.c].
* **Data Analysis:** Counting even numbers across distributed matrix rows [Tutorial 05, Question2.c].
* **Diagonal Search:** Finding maximum values across primary and secondary matrix diagonals [Tutorial 05, Question3.c].
* **Row-wise Sorting:** Distributing and sorting matrix rows in ascending order [Tutorial 05, Question4.c].

## Compilation and Execution

These programs are designed for standard C environments linked with the MPI library (e.g., MS-MPI on Windows).

Run the built executables via the command line, specifying the required number of parallel processes:

```bash
mpiexec -n <number_of_processes> <executable_name.exe>

```
