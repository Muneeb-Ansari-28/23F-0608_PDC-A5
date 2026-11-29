# Commit Plan - PDC Assignment 5

The assignment gives **ZERO marks** for the commit part if everything is one bulk upload or if all
commits fall within one hour. It needs **at least 10 meaningful commits across different sessions**.
This plan has **15 commits over 5 working sessions**. Do each session on a different day (or at least
several hours apart), and only commit a step after you have actually run / read the code in it.

> Tip: do not copy all files in at once. Add only the files listed for each commit, run the
> command shown, then commit. Do not back-date commits - the real timestamps are what get checked.

Note: adapted from the Assignment 4 template. The new repo is **23F-0608_PDC-A5** and the code
source is **PDC-A5** (single bulk commit). The file list below matches the actual PDC-A5 contents,
including the `submission/` package, which the template omitted.

## One-time setup (before Session 1)

```bash
mkdir 23F-0608_PDC-A5 && cd 23F-0608_PDC-A5
git init
git branch -M main
# create an empty public repo named 23F-0608_PDC-A5 on GitHub, then:
git remote add origin https://github.com/Muneeb-Ansari-28/23F-0608_PDC-A5.git
```

## Session 1 - Project skeleton + Q1 (Sat 28 Nov, evening)

| # | What to commit | Files to `git add` | Commit message |
|---|---|---|---|
| 1 | Repo scaffolding | `.gitignore`, `requirements.txt`, empty folders with `.gitkeep` (`src/ results/ figures/ q1_mpi_p2p/ q2_mpi_collectives/ outputs/`) | `Initialize repo structure, requirements and .gitignore` |
| 2 | Program 1A | `q1_mpi_p2p/prog1a_chain.c`, `outputs/q1a_output.txt` | `Add Program 1A: MPI_Send/Recv chain 42->84->94 with tags` |
| 3 | Program 1B blocking | `q1_mpi_p2p/prog1b_ring_blocking.c` | `Add 1B ring with blocking send/recv (even-send-first ordering)` |

**Wait at least a few hours before Session 2.**

## Session 2 - Rest of Q1 (Sat 28 Nov, night)

| # | What to commit | Files | Commit message |
|---|---|---|---|
| 4 | 1B non-blocking + outputs | `q1_mpi_p2p/prog1b_ring_nonblocking.c`, `outputs/q1b_output.txt` | `Add 1B non-blocking ring using Isend/Irecv/Waitall; outputs for p=4,6` |
| 5 | Program 1C | `q1_mpi_p2p/prog1c_alltoall.c`, `outputs/q1c_output.txt` | `Add 1C deadlock-free all-to-all with rank-ordered send/recv; verify p=3` |

## Session 3 - Q2 collectives (Sun 29 Nov, morning)

| # | What to commit | Files | Commit message |
|---|---|---|---|
| 6 | Program 2A | `q2_mpi_collectives/prog2a_array_sum.c`, `outputs/q2a_output.txt` | `Add 2A parallel array sum with MPI_Scatter and MPI_Reduce, PASS check and Wtime` |
| 7 | Program 2B | `q2_mpi_collectives/prog2b_prime_counter.c`, `outputs/q2b_output.txt` | `Add 2B prime counter with packed MPI_Bcast and MPI_Gather` |
| 8 | Program 2C | `q2_mpi_collectives/prog2c_matvec.c`, `outputs/q2c_output.txt` | `Add 2C matrix-vector multiply via Bcast, Scatter, Gather with serial check` |

## Session 4 - Q3 code (Sun 29 Nov, afternoon)

| # | What to commit | Files | Commit message |
|---|---|---|---|
| 9 | Serial + parallel pi | `src/main.py` (benchmark part) | `Add serial and multiprocessing Monte-Carlo pi implementations with timing loop` |
| 10 | Metrics engine | `src/metrics.py` | `Add metrics engine: speedup, efficiency, cost, overhead, serial fraction` |
| 11 | Bonus + chaining | `src/metrics.py` (iso-efficiency), `src/main.py` (calls metrics/plot) | `Add iso-efficiency estimate and end-to-end run from main.py` |
| 12 | Plots | `src/plot.py` | `Plot speedup vs p with ideal line, plus time, efficiency, overhead and dashboard` |

(Tip: if you wrote main.py in one go, temporarily comment out parts, or do small real edits between
commits - e.g. add the bonus function in its own edit.)

## Session 5 - Run on your machine, results, README, submission (Sun 29 Nov, evening — finish by 21:00)

| # | What to commit | Files | Commit message |
|---|---|---|---|
| 13 | Generated data | run `python src/main.py`, then add `results/raw_timings.csv`, `results/metrics.csv`, `figures/*.png`, `outputs/q3_terminal_output.txt` | `Add measured timings, metrics.csv and generated figures from my machine` |
| 14 | Documentation | `README.md`, `commit-plan.md` | `Write README: machine specs, results table, figures and performance analysis` |
| 15 | Submission package | `submission/PDC_Assignment_5_MuneebAkbar_23F-0608.docx`, `submission/evidence/*.png` | `Add submission package: assignment report and evidence screenshots` |

## Final checklist

```bash
git log --oneline          # >= 10 commits, messages describe the work
git log --format="%h %ad %s" --date=iso   # confirm commits are spread over different days/sessions
git push -u origin main
cd .. && zip -r PDCA5-23F-0608.zip 23F-0608_PDC-A5   # includes the .git folder
```

- [ ] Repo is **public** and named `23F-0608_PDC-A5`
- [ ] README has your **machine specs**, your **own** results table and figures, and 250+ word analysis
- [ ] Repo link at the top of the PDF and posted on Google Classroom
- [ ] ZIP contains the `.git` folder
- [ ] Screenshots of the MPI outputs (Q1/Q2) are in the PDF (the text outputs in `outputs/` match)
