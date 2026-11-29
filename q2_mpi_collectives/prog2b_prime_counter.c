/*
 * Program 2B: Distributed prime counter using MPI_Bcast + MPI_Gather.
 * Usage: mpirun -np 4 ./prog2b a b      (e.g. 2 100000 -> 9592 primes)
 * Process r checks [a + r*chunk, a + (r+1)*chunk - 1]; the last process
 * also takes the remainder up to b so the whole range is covered.
 * Compile: mpicc -O2 -o prog2b prog2b_prime_counter.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

static int is_prime(long n) {
    if (n < 2) return 0;
    if (n < 4) return 1;
    if (n % 2 == 0) return 0;
    for (long i = 3; i * i <= n; i += 2)
        if (n % i == 0) return 0;
    return 1;
}

int main(int argc, char *argv[]) {
    int rank, p;
    long range[2];                       /* packed {a, b} for a single Bcast */

    if (MPI_Init(&argc, &argv) != MPI_SUCCESS) {
        fprintf(stderr, "MPI_Init failed\n");
        return EXIT_FAILURE;
    }
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);

    if (rank == 0) {
        if (argc != 3) {
            fprintf(stderr, "Usage: mpirun -np P %s a b\n", argv[0]);
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
        range[0] = atol(argv[1]);
        range[1] = atol(argv[2]);
        if (range[0] > range[1]) {
            fprintf(stderr, "a must be <= b\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
    }

    /* One broadcast sends both a and b */
    MPI_Bcast(range, 2, MPI_LONG, 0, MPI_COMM_WORLD);
    long a = range[0], b = range[1];

    long total_len = b - a + 1;
    long chunk = total_len / p;
    long lo = a + rank * chunk;
    long hi = (rank == p - 1) ? b : lo + chunk - 1;   /* last rank takes remainder */

    long local_count = 0;
    for (long n = lo; n <= hi; n++) local_count += is_prime(n);

    long *counts = NULL;
    if (rank == 0) counts = malloc(p * sizeof(long));

    /* Collect one count from every process into counts[] at root */
    MPI_Gather(&local_count, 1, MPI_LONG, counts, 1, MPI_LONG, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        long total = 0;
        for (int r = 0; r < p; r++) {
            long rlo = a + r * chunk;
            long rhi = (r == p - 1) ? b : rlo + chunk - 1;
            printf("Process %d: range [%ld, %ld] -> %ld primes\n", r, rlo, rhi, counts[r]);
            total += counts[r];
        }
        printf("Total primes between %ld and %ld: %ld\n", a, b, total);
        free(counts);
    }
    MPI_Finalize();
    return EXIT_SUCCESS;
}
