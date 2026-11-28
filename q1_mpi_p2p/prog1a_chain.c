/*
 * Program 1A: Point-to-Point Message Chain (exactly 4 processes)
 * Chain: P0 (42) -> P1 (x2 = 84) -> P2 (+10 = 94) -> P3 prints.
 * Compile: mpicc -o prog1a prog1a_chain.c
 * Run:     mpirun -np 4 ./prog1a
 */
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define TAG_0_TO_1 100
#define TAG_1_TO_2 101
#define TAG_2_TO_3 102

int main(int argc, char *argv[]) {
    int rank, size, x, rc;
    MPI_Status status;

    /* Initialise the MPI runtime */
    rc = MPI_Init(&argc, &argv);
    if (rc != MPI_SUCCESS) {
        fprintf(stderr, "MPI_Init failed\n");
        return EXIT_FAILURE;
    }

    /* Get this process's rank and total process count */
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    /* Program requires exactly 4 processes */
    if (size != 4) {
        if (rank == 0)
            fprintf(stderr, "Error: run with exactly 4 processes (mpirun -np 4)\n");
        MPI_Finalize();
        return EXIT_FAILURE;
    }

    if (rank == 0) {
        x = 42;
        printf("P0: initialised x = %d, sending %d to P1\n", x, x);
        /* Blocking send of one int to rank 1 with tag TAG_0_TO_1 */
        MPI_Send(&x, 1, MPI_INT, 1, TAG_0_TO_1, MPI_COMM_WORLD);
    } else if (rank == 1) {
        /* Blocking receive from rank 0 matching the same tag */
        MPI_Recv(&x, 1, MPI_INT, 0, TAG_0_TO_1, MPI_COMM_WORLD, &status);
        int recvd = x;
        x *= 2;
        printf("P1: received %d from P0, multiplied by 2, sending %d to P2\n", recvd, x);
        /* Forward the doubled value to rank 2 */
        MPI_Send(&x, 1, MPI_INT, 2, TAG_1_TO_2, MPI_COMM_WORLD);
    } else if (rank == 2) {
        /* Receive the value produced by rank 1 */
        MPI_Recv(&x, 1, MPI_INT, 1, TAG_1_TO_2, MPI_COMM_WORLD, &status);
        int recvd = x;
        x += 10;
        printf("P2: received %d from P1, added 10, sending %d to P3\n", recvd, x);
        /* Forward the incremented value to rank 3 */
        MPI_Send(&x, 1, MPI_INT, 3, TAG_2_TO_3, MPI_COMM_WORLD);
    } else { /* rank == 3 */
        /* Receive the final value and print the completed chain */
        MPI_Recv(&x, 1, MPI_INT, 2, TAG_2_TO_3, MPI_COMM_WORLD, &status);
        printf("P3: received %d from P2. Final value = %d\n", x, x);
        printf("Chain: 42 -> 84 -> 94 -> printed by P3\n");
    }

    /* Shut down MPI */
    MPI_Finalize();
    return EXIT_SUCCESS;
}
