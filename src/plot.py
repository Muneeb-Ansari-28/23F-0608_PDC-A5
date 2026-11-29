"""
PDC Assignment 4 - Q3 Part C: Automated visualisation.
Reads results/metrics.csv and writes five PNGs into figures/.
"""
import os

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import pandas as pd

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
METRICS_CSV = os.path.join(ROOT, "results", "metrics.csv")
FIG_DIR = os.path.join(ROOT, "figures")


def _label(n):
    return f"n = 10^{len(str(int(n))) - 1}"


def p_time(ax, df):
    for n, g in df.groupby("n"):
        ax.plot(g.p, g.T_P, marker="o", label=_label(n))
    ax.set(title="Execution Time vs. Number of Processes",
           xlabel="Number of processes p", ylabel="Execution time T_P (seconds)",
           xscale="log", yscale="log")
    ax.set_xticks(sorted(df.p.unique()), labels=[str(v) for v in sorted(df.p.unique())])
    ax.grid(True, which="both", alpha=0.3)
    ax.legend()


def p_speedup(ax, df):
    for n, g in df.groupby("n"):
        ax.plot(g.p, g.speedup, marker="o", label=_label(n))
    ps = sorted(df.p.unique())
    ax.plot(ps, ps, "k--", label="Ideal linear speedup (S = p)")
    ax.set(title="Speedup vs. Number of Processes",
           xlabel="Number of processes p", ylabel="Speedup S = T_S / T_P (unitless)")
    ax.set_xticks(ps)
    ax.grid(True, alpha=0.3)
    ax.legend()


def p_eff(ax, df):
    for n, g in df.groupby("n"):
        ax.plot(g.p, g.efficiency, marker="o", label=_label(n))
    ax.axhline(0.6, color="gray", ls=":", label="E = 0.6 threshold")
    ax.set(title="Efficiency vs. Number of Processes",
           xlabel="Number of processes p", ylabel="Efficiency E = S / p (unitless)")
    ax.set_xticks(sorted(df.p.unique()))
    ax.grid(True, alpha=0.3)
    ax.legend()


def p_overhead(ax, df):
    for n, g in df.groupby("n"):
        ax.plot(g.p, g.overhead, marker="o", label=_label(n))
    ax.axhline(0, color="gray", lw=0.8)
    ax.set(title="Total Overhead vs. Number of Processes",
           xlabel="Number of processes p", ylabel="Total overhead T_o = p*T_P - T_S (seconds)")
    ax.set_xticks(sorted(df.p.unique()))
    ax.grid(True, alpha=0.3)
    ax.legend()


def main():
    df = pd.read_csv(METRICS_CSV)
    os.makedirs(FIG_DIR, exist_ok=True)
    plots = [("1_time_vs_p.png", p_time), ("2_speedup_vs_p.png", p_speedup),
             ("3_efficiency_vs_p.png", p_eff), ("4_overhead_vs_p.png", p_overhead)]
    for fname, fn in plots:
        fig, ax = plt.subplots(figsize=(7, 4.5))
        fn(ax, df)
        fig.tight_layout()
        fig.savefig(os.path.join(FIG_DIR, fname), dpi=150)
        plt.close(fig)

    fig, axes = plt.subplots(2, 2, figsize=(13, 9))
    for ax, (_, fn) in zip(axes.ravel(), plots):
        fn(ax, df)
    fig.suptitle("Monte-Carlo pi: Parallel Performance Dashboard", fontsize=15)
    fig.tight_layout()
    fig.savefig(os.path.join(FIG_DIR, "5_dashboard.png"), dpi=150)
    plt.close(fig)
    print(f"Saved 5 figures to {FIG_DIR}")


if __name__ == "__main__":
    main()
