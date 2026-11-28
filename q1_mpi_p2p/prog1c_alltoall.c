/*
 * Program 1C: All-to-all exchange using only MPI_Send / MPI_Recv.
 * local_data[i] = rank*10 + i; send local_data[j] to process j;
 * recv_buf[j] = value received from process j.
 * Verification: recv_buf[i] on process j must equal i*10 + j.
 *
 * Deadlock-free strategy: for every pair (i, j) with i < j, the LOWER rank
 * sends first and then receives, while the HIGHER rank receives first and
 * then sends. Pairs are processed in a fixed partner order (j = 0..p-1), so
 * every Send always meets a matching Recv and no cyclic wait can form.
 * Compile: mpicc -o prog1c prog1c_alltoall.c
 * Run:     mpirun -np 3 ./prog1c
 */
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define TAG 11

int main(int argc, char *argv[]) {
    int rank, p, rc;
    MPI_Status status;

    rc = MPI_Init(&argc, &argv);
    if (rc != MPI_SUCCESS) { fprintf(stderr, "MPI_Init failed\n"); return EXIT_FAILURE; }
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);

    int *local_data = malloc(p * sizeof(int));
    int *recv_buf   = malloc(p * sizeof(int));
    if (!local_data || !recv_buf) {
        fprintf(stderr, "malloc failed\n");
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    for (int i = 0; i < p; i++) local_data[i] = rank * 10 + i;
    recv_buf[rank] = local_data[rank];          /* own element: no message needed */

    for (int j = 0; j < p; j++) {
        if (j == rank) continue;
        if (rank < j) {
            /* Lower rank: send first, then receive */
            MPI_Send(&local_data[j], 1, MPI_INT, j, TAG, MPI_COMM_WORLD);
            MPI_Recv(&recv_buf[j],  1, MPI_INT, j, TAG, MPI_COMM_WORLD, &status);
        } else {
            /* Higher rank: receive first, then send */
            MPI_Recv(&recv_buf[j],  1, MPI_INT, j, TAG, MPI_COMM_WORLD, &status);
            MPI_Send(&local_data[j], 1, MPI_INT, j, TAG, MPI_COMM_WORLD);
        }
    }

    /* Verify recv_buf[i] == i*10 + rank */
    int ok = 1;
    for (int i = 0; i < p; i++) if (recv_buf[i] != i * 10 + rank) ok = 0;

    /* Serialise printing by rank for readable output */
    for (int r = 0; r < p; r++) {
        MPI_Barrier(MPI_COMM_WORLD);
        if (r == rank) {
            printf("Process %d recv_buf = [", rank);
            for (int i = 0; i < p; i++) printf("%d%s", recv_buf[i], i < p - 1 ? ", " : "");
            printf("]  verification: %s\n", ok ? "PASS" : "FAIL");
            fflush(stdout);
        }
    }

    free(local_data);
    free(recv_buf);
    MPI_Finalize();
    return EXIT_SUCCESS;
}
