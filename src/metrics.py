"""
PDC Assignment 4 - Q3 Part B: Metrics engine.
Reads results/raw_timings.csv, takes the MEDIAN of repeated runs, and computes
speedup, efficiency, cost, total overhead and Karp-Flatt (Amdahl) serial fraction
for every (n, p). Writes results/metrics.csv and prints a table.
"""
import os

import numpy as np
import pandas as pd

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
RAW_CSV = os.path.join(ROOT, "results", "raw_timings.csv")
METRICS_CSV = os.path.join(ROOT, "results", "metrics.csv")


# ---- the five metric functions -------------------------------------------
def speedup(ts, tp):
    """S = T_S / T_P"""
    return ts / tp


def efficiency(s, p):
    """E = S / p"""
    return s / p


def cost(p, tp):
    """C = p * T_P"""
    return p * tp


def total_overhead(p, tp, ts):
    """T_o = p * T_P - T_S"""
    return p * tp - ts


def serial_fraction(s, p):
    """f = (1/S - 1/p) / (1 - 1/p); undefined for p = 1."""
    if p == 1:
        return float("nan")
    return (1.0 / s - 1.0 / p) / (1.0 - 1.0 / p)


# ---- pipeline --------------------------------------------------------------
def compute_metrics(raw):
    med = raw.groupby(["workload", "n", "p"])["time_sec"].median().reset_index()
    ts_map = med[med.workload == "serial"].set_index("n")["time_sec"]
    par = med[med.workload == "parallel"]
    rows = []
    for _, r in par.sort_values(["n", "p"]).iterrows():
        n, p, tp = int(r.n), int(r.p), float(r.time_sec)
        ts = float(ts_map[n])
        s = speedup(ts, tp)
        rows.append({
            "n": n, "p": p, "T_S": ts, "T_P": tp,
            "speedup": s,
            "efficiency": efficiency(s, p),
            "cost": cost(p, tp),
            "overhead": total_overhead(p, tp, ts),
            "serial_fraction": serial_fraction(s, p),
        })
    return pd.DataFrame(rows)


def isoefficiency_estimate(df, target=0.6):
    """
    Bonus: estimate n needed for E >= target at each p.
    Model: E = 1 / (1 + T_o/T_S). T_S ~ k*n (linear workload), T_o ~ a*n^b
    fitted per p in log-log space. Solve k*n = (target/(1-target)) ... i.e.
    T_o/T_S <= (1-target)/target.
    """
    out = {}
    for p, g in df.groupby("p"):
        g = g.sort_values("n")
        ok = g[g.efficiency >= target]
        if not ok.empty:
            out[p] = (int(ok.n.min()), "measured")
            continue
        k = float(np.mean(g.T_S / g.n))
        pos = g[g.overhead > 0]
        if len(pos) < 2:
            out[p] = (None, "not estimable (too little positive overhead data)")
            continue
        b, loga = np.polyfit(np.log(pos.n), np.log(pos.overhead), 1)
        a = np.exp(loga)
        ratio = (1 - target) / target
        # need a*n^b / (k*n) <= ratio  ->  n^(b-1) <= ratio*k/a
        if b >= 1.0:
            out[p] = (None, f"overhead grows ~n^{b:.2f}; target not reachable by enlarging n here")
        else:
            n_req = (ratio * k / a) ** (1.0 / (b - 1.0))
            out[p] = (int(n_req), f"extrapolated (T_o ~ n^{b:.2f})")
    return out


def print_table(df):
    cols = ["n", "p", "T_S(s)", "T_P(s)", "S", "E", "C(s)", "T_o(s)", "f"]
    widths = [12, 3, 9, 9, 7, 7, 9, 9, 8]
    hdr = " ".join(c.rjust(w) for c, w in zip(cols, widths))
    print("\n" + hdr)
    print("-" * len(hdr))
    for _, r in df.iterrows():
        f = "   n/a" if np.isnan(r.serial_fraction) else f"{r.serial_fraction:8.4f}"
        print(f"{int(r.n):>12,} {int(r.p):>3} {r.T_S:9.4f} {r.T_P:9.4f} {r.speedup:7.3f} "
              f"{r.efficiency:7.3f} {r.cost:9.4f} {r.overhead:9.4f} {f:>8}")


def main():
    raw = pd.read_csv(RAW_CSV)
    df = compute_metrics(raw)
    df.to_csv(METRICS_CSV, index=False, float_format="%.6f")
    print_table(df)
    print(f"\nSaved metrics to {METRICS_CSV}")
    print("\nBonus - problem size needed for E >= 0.6 at each p:")
    for p, (n, how) in isoefficiency_estimate(df).items():
        print(f"  p={p}: n ~ {n:,} ({how})" if n else f"  p={p}: {how}")


if __name__ == "__main__":
    main()
