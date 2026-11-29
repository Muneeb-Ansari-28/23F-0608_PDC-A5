/*
 * Program 2C: Parallel matrix-vector multiply y = A x with
 * MPI_Bcast (x), MPI_Scatter (rows of A), MPI_Gather (y).
 * M = 8, A[i][j] = i + j, x[i] = i + 1. Needs M % p == 0.
 * Compile: mpicc -o prog2c prog2c_matvec.c
 * Run:     mpirun -np 2 ./prog2c ; mpirun -np 4 ./prog2c
 */
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define M 8

int main(int argc, char *argv[]) {
    int rank, p;
    double A[M * M], x[M], y[M], y_serial[M];

    if (MPI_Init(&argc, &argv) != MPI_SUCCESS) {
        fprintf(stderr, "MPI_Init failed\n");
        return EXIT_FAILURE;
    }
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);

    if (M % p != 0) {
        if (rank == 0) fprintf(stderr, "M (=%d) must be divisible by p\n", M);
        MPI_Finalize();
        return EXIT_FAILURE;
    }
    int rows = M / p;

    if (rank == 0) {
        for (int i = 0; i < M; i++) {
            x[i] = i + 1;
            for (int j = 0; j < M; j++) A[i * M + j] = i + j;
        }
    }

    /* Every process needs the whole vector x */
    MPI_Bcast(x, M, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    /* Each process gets M/p consecutive rows of A */
    double *local_A = malloc(rows * M * sizeof(double));
    double *local_y = malloc(rows * sizeof(double));
    MPI_Scatter(A, rows * M, MPI_DOUBLE, local_A, rows * M, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    for (int i = 0; i < rows; i++) {
        local_y[i] = 0.0;
        for (int j = 0; j < M; j++) local_y[i] += local_A[i * M + j] * x[j];
    }

    /* Assemble the pieces in rank order at root */
    MPI_Gather(local_y, rows, MPI_DOUBLE, y, rows, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        for (int i = 0; i < M; i++) {
            y_serial[i] = 0.0;
            for (int j = 0; j < M; j++) y_serial[i] += A[i * M + j] * x[j];
        }
        printf("p = %d, rows per process = %d\n", p, rows);
        printf("Parallel y = [");
        for (int i = 0; i < M; i++) printf("%.0f%s", y[i], i < M - 1 ? ", " : "");
        printf("]\n");
        printf("Serial   y = [");
        for (int i = 0; i < M; i++) printf("%.0f%s", y_serial[i], i < M - 1 ? ", " : "");
        printf("]\n");
        int ok = 1;
        for (int i = 0; i < M; i++) if (y[i] != y_serial[i]) ok = 0;
        printf("Comparison: %s\n", ok ? "PASS (parallel == serial)" : "FAIL");
    }
    free(local_A);
    free(local_y);
    MPI_Finalize();
    return EXIT_SUCCESS;
}
