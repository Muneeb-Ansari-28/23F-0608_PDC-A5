/*
 * Program 2A: Parallel array sum with MPI_Scatter and MPI_Reduce.
 * arr[i] = i+1, N = 1,000,000. Expected sum = N*(N+1)/2.
 * N must be divisible by p (true for p = 1, 2, 4, 5, 8 ...).
 * Compile: mpicc -O2 -o prog2a prog2a_array_sum.c
 * Run:     mpirun -np 4 ./prog2a
 */
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define N 1000000L

int main(int argc, char *argv[]) {
    int rank, p;
    long long *arr = NULL;

    if (MPI_Init(&argc, &argv) != MPI_SUCCESS) {
        fprintf(stderr, "MPI_Init failed\n");
        return EXIT_FAILURE;
    }
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);

    if (N % p != 0) {
        if (rank == 0) fprintf(stderr, "N must be divisible by p\n");
        MPI_Finalize();
        return EXIT_FAILURE;
    }
    long chunk = N / p;

    if (rank == 0) {
        arr = malloc(N * sizeof(long long));
        if (!arr) { fprintf(stderr, "malloc failed\n"); MPI_Abort(MPI_COMM_WORLD, 1); }
        for (long i = 0; i < N; i++) arr[i] = i + 1;
    }
    long long *local = malloc(chunk * sizeof(long long));
    if (!local) { fprintf(stderr, "malloc failed\n"); MPI_Abort(MPI_COMM_WORLD, 1); }

    MPI_Barrier(MPI_COMM_WORLD);          /* sync so timing starts together */
    double t0 = MPI_Wtime();

    /* Distribute equal chunks of arr from root to every process */
    MPI_Scatter(arr, chunk, MPI_LONG_LONG, local, chunk, MPI_LONG_LONG, 0, MPI_COMM_WORLD);

    long long local_sum = 0;
    for (long i = 0; i < chunk; i++) local_sum += local[i];

    long long global_sum = 0;
    /* Combine local sums with MPI_SUM at root */
    MPI_Reduce(&local_sum, &global_sum, 1, MPI_LONG_LONG, MPI_SUM, 0, MPI_COMM_WORLD);

    double t1 = MPI_Wtime();

    if (rank == 0) {
        long long expected = (long long)N * (N + 1) / 2;
        printf("p = %d, N = %ld\n", p, N);
        printf("Global sum = %lld, expected = %lld -> %s\n",
               global_sum, expected, global_sum == expected ? "PASS" : "FAIL");
        printf("Elapsed time = %.6f s\n", t1 - t0);
        free(arr);
    }
    free(local);
    MPI_Finalize();
    return EXIT_SUCCESS;
}
