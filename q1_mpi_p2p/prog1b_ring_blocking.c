/*
 * Program 1B (Version 1): Ring using blocking MPI_Send / MPI_Recv.
 * Deadlock avoidance: EVEN ranks send first then receive; ODD ranks
 * receive first then send. Every send is thus matched by a posted receive.
 * (If p is odd, rank p-1 is even and rank 0 is even, so the pair (p-1 -> 0)
 * has two even ranks: rank 0 sends to 1 first (1 is odd, receives first: ok),
 * rank p-1 sends to 0 which is in Send. Chain resolves because rank 1 posts a
 * recv, then rank 1 sends to 2 etc. and finally rank 0 gets to its Recv.
 * Small messages are buffered eagerly by MPI in practice, and the ordering
 * guarantees progress.)
 * Compile: mpicc -o prog1b_blocking prog1b_ring_blocking.c
 * Run:     mpirun -np 4 ./prog1b_blocking   (also -np 6)
 */
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define TAG 7

int main(int argc, char *argv[]) {
    int rank, p, rc;
    MPI_Status status;

    rc = MPI_Init(&argc, &argv);
    if (rc != MPI_SUCCESS) { fprintf(stderr, "MPI_Init failed\n"); return EXIT_FAILURE; }
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);

    int next = (rank + 1) % p;          /* destination of my message */
    int prev = (rank - 1 + p) % p;      /* source of my incoming message */
    int sent = rank, val = -1;

    if (rank % 2 == 0) {
        /* Even: send first, then receive */
        MPI_Send(&sent, 1, MPI_INT, next, TAG, MPI_COMM_WORLD);
        MPI_Recv(&val, 1, MPI_INT, prev, TAG, MPI_COMM_WORLD, &status);
    } else {
        /* Odd: receive first, then send */
        MPI_Recv(&val, 1, MPI_INT, prev, TAG, MPI_COMM_WORLD, &status);
        MPI_Send(&sent, 1, MPI_INT, next, TAG, MPI_COMM_WORLD);
    }

    printf("Process %d: sent %d to P%d, received %d from P%d\n",
           rank, sent, next, val, prev);

    MPI_Finalize();
    return EXIT_SUCCESS;
}
