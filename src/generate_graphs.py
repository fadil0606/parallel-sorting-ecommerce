import csv
import os
import matplotlib.pyplot as plt

INPUT_FILE = "results/hasil_pengujian.csv"
OUTPUT_DIR = "results"

results = []

with open(INPUT_FILE, "r", newline="") as file:
    reader = csv.DictReader(file)

    for row in reader:
        times = [
            float(row[f"Pengujian_{i}_ms"])
            for i in range(1, 6)
        ]

        average = sum(times) / len(times)

        results.append({
            "method": row["Metode"],
            "configuration": row["Konfigurasi"],
            "average": average
        })

serial_time = next(
    item["average"]
    for item in results
    if item["method"] == "Serial"
)

for item in results:
    if item["method"] == "Serial":
        item["speedup"] = 1.0
        item["efficiency"] = 100.0
    else:
        processors = int(item["configuration"].split()[0])
        item["speedup"] = serial_time / item["average"]
        item["efficiency"] = (
            item["speedup"] / processors
        ) * 100

parallel_results = [
    item for item in results
    if item["method"] != "Serial"
]

labels = [
    f'{item["method"]}\n{item["configuration"]}'
    for item in results
]

parallel_labels = [
    f'{item["method"]}\n{item["configuration"]}'
    for item in parallel_results
]

os.makedirs(OUTPUT_DIR, exist_ok=True)

plt.rcParams.update({
    "font.size": 10,
    "axes.titlesize": 14,
    "axes.labelsize": 11
})

# Grafik 1: Waktu Eksekusi
plt.figure(figsize=(11, 6))

bars = plt.bar(
    labels,
    [item["average"] for item in results]
)

plt.title("Perbandingan Waktu Eksekusi Parallel Sorting")
plt.xlabel("Metode dan Konfigurasi")
plt.ylabel("Waktu Eksekusi (ms)")
plt.grid(axis="y", linestyle="--", alpha=0.4)

for bar in bars:
    height = bar.get_height()
    plt.text(
        bar.get_x() + bar.get_width() / 2,
        height,
        f"{height:.3f}",
        ha="center",
        va="bottom"
    )

plt.tight_layout()
plt.savefig(f"{OUTPUT_DIR}/grafik_waktu.png", dpi=300)
plt.close()

# Grafik 2: Speedup
plt.figure(figsize=(10, 6))

bars = plt.bar(
    parallel_labels,
    [item["speedup"] for item in parallel_results]
)

plt.title("Perbandingan Speedup Parallel Sorting")
plt.xlabel("Metode dan Konfigurasi")
plt.ylabel("Speedup (kali)")
plt.axhline(y=1, linestyle="--", label="Baseline Serial")
plt.legend()
plt.grid(axis="y", linestyle="--", alpha=0.4)

for bar in bars:
    height = bar.get_height()
    plt.text(
        bar.get_x() + bar.get_width() / 2,
        height,
        f"{height:.3f}x",
        ha="center",
        va="bottom"
    )

plt.tight_layout()
plt.savefig(f"{OUTPUT_DIR}/grafik_speedup.png", dpi=300)
plt.close()

# Grafik 3: Efficiency
plt.figure(figsize=(10, 6))

bars = plt.bar(
    parallel_labels,
    [item["efficiency"] for item in parallel_results]
)

plt.title("Perbandingan Efficiency Parallel Sorting")
plt.xlabel("Metode dan Konfigurasi")
plt.ylabel("Efficiency (%)")
plt.axhline(y=100, linestyle="--", label="Efficiency 100%")
plt.legend()
plt.grid(axis="y", linestyle="--", alpha=0.4)

for bar in bars:
    height = bar.get_height()
    plt.text(
        bar.get_x() + bar.get_width() / 2,
        height + 2,
        f"{height:.2f}%",
        ha="center",
        va="bottom"
    )

plt.tight_layout()
plt.savefig(f"{OUTPUT_DIR}/grafik_efficiency.png", dpi=300)
plt.close()

print("\n==========================================")
print("       PEMBUATAN GRAFIK BERHASIL")
print("==========================================")
print("1. results/grafik_waktu.png")
print("2. results/grafik_speedup.png")
print("3. results/grafik_efficiency.png")
print("\nProses selesai.")
