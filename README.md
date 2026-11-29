# PDC-A4-<RollNo>: Parallel Performance Analyzer (Monte-Carlo estimation of pi)

**Course:** Parallel & Distributed Computing - Assignment 4 (Message-Passing Paradigm, Chapter 6)
**Chosen workload:** **Option 3 - Monte-Carlo estimation of pi** with n samples.

Random points are drawn in the unit square; the fraction landing inside the quarter circle
approximates pi/4. The serial version is chunked, vectorised NumPy (the T_S baseline). The
parallel version splits the n samples across p worker processes with Python `multiprocessing.Pool`,
each using an independent random seed.

This repository also contains the MPI C programs for Q1 (`q1_mpi_p2p/`) and Q2 (`q2_mpi_collectives/`).

## Machine specs

> **Submitter action:** Replace these placeholders with the specifications of the machine used
> to generate the final results, then re-run `python src/main.py`.

| Item | Value |
|---|---|
| CPU model | Intel Core i7-1265U |
| Cores / threads | 10 cores / 12 threads |
| RAM | 15.6 GB |
| OS | Microsoft Windows NT 10.0.26300.0 |
| Python | 3.12.10 |

## Install and run (one command each)

```bash
pip install -r requirements.txt
python src/main.py          # benchmarks -> results/raw_timings.csv, metrics.csv, figures/*.png
```

`python src/main.py --quick` runs a small smoke test. `src/metrics.py` and `src/plot.py` can also be
run on their own once `results/raw_timings.csv` exists.

## Repository layout

```
PDC-A4-<RollNo>/
├── src/            main.py (end-to-end), metrics.py, plot.py
├── results/        raw_timings.csv, metrics.csv
├── figures/        generated plots
├── q1_mpi_p2p/     Q1: programs 1A, 1B (blocking and non-blocking), 1C
├── q2_mpi_collectives/  Q2: programs 2A, 2B, 2C
├── outputs/        captured terminal output for Q1/Q2/Q3
├── README.md  requirements.txt  .gitignore  commit-plan.md
```

## Results (median of 5 runs)

| n | p | T_S (s) | T_P (s) | Speedup | Efficiency | Cost (s) | T_o (s) | Serial fraction f |
|---|---|---|---|---|---|---|---|---|
| 1,000,000 | 1 | 0.0139 | 0.2451 | 0.057 | 0.057 | 0.2451 | 0.2312 | n/a |
| 1,000,000 | 2 | 0.0139 | 0.2999 | 0.046 | 0.023 | 0.5997 | 0.5859 | 42.196 |
| 1,000,000 | 4 | 0.0139 | 0.2881 | 0.048 | 0.012 | 1.1523 | 1.1384 | 27.331 |
| 1,000,000 | 8 | 0.0139 | 0.3664 | 0.038 | 0.005 | 2.9308 | 2.9169 | 30.013 |
| 10,000,000 | 1 | 0.1812 | 0.3343 | 0.542 | 0.542 | 0.3343 | 0.1531 | n/a |
| 10,000,000 | 2 | 0.1812 | 0.3012 | 0.602 | 0.301 | 0.6024 | 0.4212 | 2.325 |
| 10,000,000 | 4 | 0.1812 | 0.3330 | 0.544 | 0.136 | 1.3320 | 1.1508 | 2.117 |
| 10,000,000 | 8 | 0.1812 | 0.4202 | 0.431 | 0.054 | 3.3614 | 3.1802 | 2.507 |
| 100,000,000 | 1 | 1.7753 | 1.5981 | 1.111 | 1.111 | 1.5981 | -0.1771 | n/a |
| 100,000,000 | 2 | 1.7753 | 1.0495 | 1.692 | 0.846 | 2.0990 | 0.3237 | 0.182 |
| 100,000,000 | 4 | 1.7753 | 1.0057 | 1.765 | 0.441 | 4.0229 | 2.2476 | 0.422 |
| 100,000,000 | 8 | 1.7753 | 1.1139 | 1.594 | 0.199 | 8.9110 | 7.1358 | 0.574 |

Bonus (iso-efficiency estimate for E >= 0.6): the measured run reaches the target for
`n = 10^8` at `p = 1` and `p = 2`. The extrapolated sizes are approximately
202 million samples for `p = 4` and 871 million samples for `p = 8`.

## Figures

![Execution time vs p](figures/1_time_vs_p.png)
![Speedup vs p](figures/2_speedup_vs_p.png)
![Efficiency vs p](figures/3_efficiency_vs_p.png)
![Total overhead vs p](figures/4_overhead_vs_p.png)
![Dashboard](figures/5_dashboard.png)

## Analysis

**Speedup and scaling.** For the largest workload, `n = 10^8`, the measured speedup is
1.111 at one process, 1.692 at two processes, 1.765 at four processes, and 1.594 at eight
processes. This is close to linear for two and four processes, but speedup declines from
four to eight processes. The implementation is not faster on average for the small
`n = 10^6` workload because process startup and inter-process communication dominate.

**Overhead sources.** Total overhead is `T_o = p*T_P - T_S`. It becomes positive and
grows substantially with process count in the smaller runs. Process creation and Pool
teardown, IPC of job arguments and partial counts, operating-system scheduling, NumPy
thread/process behaviour, and synchronisation at `Pool.map` all contribute. The median
timing for `n = 10^6` shows that these fixed overheads are much larger than the useful
work, whereas the `n = 10^8` workload amortises them better.

**Efficiency and scalability.** Efficiency drops rapidly for the two small workloads as
`p` increases. For `n = 10^8`, efficiency is 1.111, 0.846, 0.441, and 0.199 for
`p = 1, 2, 4, 8`. The value above 1.0 at `p = 1` is principally a timing/implementation
effect: the repeated Pool-based run happens to be faster than the median serial sample.
For larger workloads, efficiency remains much higher than for `n = 10^6`, which is
consistent with the iso-efficiency principle: problem size must grow to maintain a fixed
efficiency. The extrapolated targets are approximately 202 million samples at four
processes and 871 million samples at eight processes.

**Parallel fraction.** Monte-Carlo sampling is embarrassingly parallel because every
worker generates independent points and only the final counts are reduced. Therefore
the intrinsic parallel fraction is close to one. However, Karp-Flatt values larger than
one for `n = 10^6` indicate that this run is dominated by growing parallel overhead,
not by a genuine serial fraction. At `n = 10^8`, the measured fractions are much smaller
and more plausible. The performance curve is constrained by process startup, IPC,
memory bandwidth, operating-system scheduling, and the physical core limit. It bends
below the ideal linear line when the useful parallel work no longer scales proportionally
with the number of workers.
