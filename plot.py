import csv
import os
import statistics
import matplotlib.pyplot as plt

os.makedirs("charts", exist_ok=True)

rows = []
with open("results.csv", "r", encoding="utf-8") as f:
    reader = csv.DictReader(f)
    for row in reader:
        rows.append(row)

def layDuLieu(problem, algo, min_n):
    ds_n = []
    for row in rows:
        if row["problem"] == problem and row["algorithm"] == algo:
            n = int(row["n"])
            if n >= min_n and n not in ds_n:
                ds_n.append(n)
    ds_n.sort()

    tb_time = []
    sd_time = []
    tb_ops = []
    sd_ops = []

    for n in ds_n:
        ds_time = []
        ds_ops = []
        for row in rows:
            if row["problem"] == problem and row["algorithm"] == algo and int(row["n"]) == n:
                ds_time.append(float(row["time_ms"]))
                ds_ops.append(float(row["ops"]))

        tb_time.append(statistics.mean(ds_time))
        tb_ops.append(statistics.mean(ds_ops))

        if len(ds_time) > 1:
            sd_time.append(statistics.stdev(ds_time))
            sd_ops.append(statistics.stdev(ds_ops))
        else:
            sd_time.append(0.0)
            sd_ops.append(0.0)

    return ds_n, tb_time, sd_time, tb_ops, sd_ops

def tinhLyThuyet(loai, n):
    if loai == "2^n * n":
        return (2 ** n) * n
    elif loai == "3^n":
        return 3 ** n
    else:
        return n * n

def veRieng(problem, algo, loai_lt, dung_log, min_n):
    ds_n, tb_time, sd_time, tb_ops, sd_ops = layDuLieu(problem, algo, min_n)

    gia_tri_lt = []
    for n in ds_n:
        gia_tri_lt.append(tinhLyThuyet(loai_lt, n))

    c_time = tb_time[-1] / gia_tri_lt[-1]
    c_ops = tb_ops[-1] / gia_tri_lt[-1]

    lt_time = []
    lt_ops = []
    for v in gia_tri_lt:
        lt_time.append(max(c_time * v, 1e-6))
        lt_ops.append(max(c_ops * v, 1.0))

    for i in range(len(tb_time)):
        if tb_time[i] < 1e-6:
            tb_time[i] = 1e-6

    fig, axes = plt.subplots(1, 2, figsize=(12, 4.8))
    fig.suptitle(problem + " - " + algo + " (O(" + loai_lt + "))", fontsize=13)

    axes[0].errorbar(ds_n, tb_time, yerr=sd_time, fmt="o-", capsize=4, label="Thuc nghiem")
    axes[0].plot(ds_n, lt_time, "--", label="Ly thuyet c * " + loai_lt)
    axes[0].set_xlabel("Kich thuoc n (ky tu)")
    axes[0].set_ylabel("Thoi gian (ms)")
    axes[0].set_title("Thoi gian thuc thi")
    if dung_log:
        axes[0].set_yscale("log")
    axes[0].grid(True)
    axes[0].legend()

    axes[1].errorbar(ds_n, tb_ops, yerr=sd_ops, fmt="s-", capsize=4, color="green", label="Thuc nghiem")
    axes[1].plot(ds_n, lt_ops, "--", color="red", label="Ly thuyet c * " + loai_lt)
    axes[1].set_xlabel("Kich thuoc n (ky tu)")
    axes[1].set_ylabel("So phep toan (ops)")
    axes[1].set_title("So phep toan co ban")
    if dung_log:
        axes[1].set_yscale("log")
    axes[1].grid(True)
    axes[1].legend()

    plt.tight_layout()
    plt.savefig("charts/" + problem + "_" + algo + ".png", dpi=150)
    plt.close()

def veSoSanh(problem):
    ds_tat_ca = ["BruteForce", "TopDown", "BottomUp", "SpaceOptimized"]
    ds_dp = ["TopDown", "BottomUp", "SpaceOptimized"]

    fig, axes = plt.subplots(1, 2, figsize=(13, 5))
    fig.suptitle("So sanh cac giai thuat - " + problem, fontsize=13)

    for algo in ds_tat_ca:
        ds_n, tb_time, sd_time, tb_ops, sd_ops = layDuLieu(problem, algo, 0)
        for i in range(len(tb_time)):
            if tb_time[i] < 1e-5:
                tb_time[i] = 1e-5
        axes[0].plot(ds_n, tb_time, "o-", label=algo)

    axes[0].set_yscale("log")
    axes[0].set_xlabel("Kich thuoc n (ky tu)")
    axes[0].set_ylabel("Thoi gian (ms) - Thang Log")
    axes[0].set_title("Tat ca 4 giai thuat")
    axes[0].grid(True)
    axes[0].legend()

    for algo in ds_dp:
        ds_n, tb_time, sd_time, tb_ops, sd_ops = layDuLieu(problem, algo, 100)
        axes[1].plot(ds_n, tb_time, "o-", label=algo)

    axes[1].set_xlabel("Kich thuoc n (ky tu)")
    axes[1].set_ylabel("Thoi gian (ms)")
    axes[1].set_title("So sanh 3 giai thuat DP (n = 100..2000)")
    axes[1].grid(True)
    axes[1].legend()

    plt.tight_layout()
    plt.savefig("charts/Compare_" + problem + ".png", dpi=150)
    plt.close()

veRieng("LCS", "BruteForce", "2^n * n", True, 0)
veRieng("LCS", "TopDown", "n^2", False, 100)
veRieng("LCS", "BottomUp", "n^2", False, 100)
veRieng("LCS", "SpaceOptimized", "n^2", False, 100)

veRieng("Levenshtein", "BruteForce", "3^n", True, 0)
veRieng("Levenshtein", "TopDown", "n^2", False, 100)
veRieng("Levenshtein", "BottomUp", "n^2", False, 100)
veRieng("Levenshtein", "SpaceOptimized", "n^2", False, 100)

veSoSanh("LCS")
veSoSanh("Levenshtein")

print("Da ve xong 10 do thi trong thu muc charts/!")