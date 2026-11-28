/*
 * Program 1B (Version 2): Ring using MPI_Isend / MPI_Irecv + MPI_Waitall.
 * Both operations are posted without blocking, so no ordering is needed
 * and deadlock is impossible.
 * Compile: mpicc -o prog1b_nonblocking prog1b_ring_nonblocking.c
 * Run:     mpirun -np 4 ./prog1b_nonblocking   (also -np 6)
 */
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define TAG 7

int main(int argc, char *argv[]) {
    int rank, p, rc;
    MPI_Request reqs[2];
    MPI_Status stats[2];

    rc = MPI_Init(&argc, &argv);
    if (rc != MPI_SUCCESS) { fprintf(stderr, "MPI_Init failed\n"); return EXIT_FAILURE; }
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);

    int next = (rank + 1) % p;
    int prev = (rank - 1 + p) % p;
    int sent = rank, val = -1;

    /* Post non-blocking receive from previous rank */
    MPI_Irecv(&val, 1, MPI_INT, prev, TAG, MPI_COMM_WORLD, &reqs[0]);
    /* Post non-blocking send to next rank */
    MPI_Isend(&sent, 1, MPI_INT, next, TAG, MPI_COMM_WORLD, &reqs[1]);
    /* Wait for both operations to complete */
    MPI_Waitall(2, reqs, stats);

    printf("Process %d: sent %d to P%d, received %d from P%d\n",
           rank, sent, next, val, prev);

    MPI_Finalize();
    return EXIT_SUCCESS;
}
