"""
PDC Assignment 4 - Q3 Part A: Serial vs Parallel Monte-Carlo estimation of pi.

Workload (Option 3): estimate pi from n random points in the unit square.
  * serial_pi(n)          - vectorised NumPy, chunked (this is T_S)
  * parallel_pi(n, p)     - multiprocessing.Pool with p workers, n/p samples each
Runs p = 1,2,4,8 and n = 1e6,1e7,1e8, 5 repeats each, saves raw timings to
results/raw_timings.csv (columns: workload, n, p, run, time_sec), then calls
metrics.py and plot.py so ONE command runs everything:

    python src/main.py            # full run
    python src/main.py --quick    # small sizes, for a fast smoke test
"""
import argparse
import csv
import os
import sys
import time
from multiprocessing import Pool

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
RESULTS = os.path.join(ROOT, "results")
RAW_CSV = os.path.join(RESULTS, "raw_timings.csv")

CHUNK = 2_000_000            # samples per vectorised batch (bounds memory use)
PROCS = [1, 2, 4, 8]
SIZES = [10**6, 10**7, 10**8]
REPEATS = 5


def count_inside(n, seed):
    """Return how many of n random points fall inside the quarter circle."""
    rng = np.random.default_rng(seed)
    inside = 0
    done = 0
    while done < n:
        m = min(CHUNK, n - done)
        x = rng.random(m)
        y = rng.random(m)
        inside += int(np.count_nonzero(x * x + y * y <= 1.0))
        done += m
    return inside


def serial_pi(n):
    """Single-threaded NumPy implementation used as the serial baseline T_S."""
    return 4.0 * count_inside(n, seed=12345) / n


def _worker(args):
    n_local, seed = args
    return count_inside(n_local, seed)


def parallel_pi(n, p):
    """Split n samples over p worker processes; independent seeds per worker."""
    base, extra = divmod(n, p)
    jobs = [(base + (1 if i < extra else 0), 1000 + i) for i in range(p)]
    with Pool(processes=p) as pool:
        inside = sum(pool.map(_worker, jobs))
    return 4.0 * inside / n


def timed(fn, *a):
    t0 = time.perf_counter()
    val = fn(*a)
    return time.perf_counter() - t0, val


def run_benchmarks(sizes, procs, repeats):
    os.makedirs(RESULTS, exist_ok=True)
    rows = []
    total = len(sizes) * repeats * (1 + len(procs))
    k = 0
    for n in sizes:
        for run in range(1, repeats + 1):
            t, est = timed(serial_pi, n)
            rows.append(("serial", n, 1, run, t))
            k += 1
            print(f"[{k}/{total}] serial   n={n:>11,} p=1 run={run} {t:8.4f}s pi~{est:.5f}", flush=True)
        for p in procs:
            for run in range(1, repeats + 1):
                t, est = timed(parallel_pi, n, p)
                rows.append(("parallel", n, p, run, t))
                k += 1
                print(f"[{k}/{total}] parallel n={n:>11,} p={p} run={run} {t:8.4f}s pi~{est:.5f}", flush=True)
    with open(RAW_CSV, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["workload", "n", "p", "run", "time_sec"])
        for r in rows:
            w.writerow([r[0], r[1], r[2], r[3], f"{r[4]:.6f}"])
    print(f"\nSaved {len(rows)} measurements to {RAW_CSV}")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--quick", action="store_true", help="tiny sizes / 2 repeats for a smoke test")
    args = ap.parse_args()

    sizes, repeats = ([10**5, 10**6], 2) if args.quick else (SIZES, REPEATS)
    run_benchmarks(sizes, PROCS, repeats)

    # Chain into the analysis stages so one command does everything
    sys.path.insert(0, HERE)
    import metrics
    import plot
    metrics.main()
    plot.main()


if __name__ == "__main__":
    main()
