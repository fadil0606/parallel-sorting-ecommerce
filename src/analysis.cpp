#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

struct Result {
    string method;
    string configuration;
    double averageTime;
    double speedup;
    double efficiency;
};

int main() {
    ifstream file("results/hasil_pengujian.csv");

    if (!file.is_open()) {
        cerr << "Gagal membuka file CSV!" << endl;
        return 1;
    }

    string line;
    getline(file, line);

    vector<Result> results;
    double serialTime = 0.0;

    while (getline(file, line)) {
        stringstream ss(line);
        vector<string> columns;
        string value;

        while (getline(ss, value, ',')) {
            columns.push_back(value);
        }

        if (columns.size() != 8) {
            cerr << "Format CSV tidak valid!" << endl;
            return 1;
        }

        double average = stod(columns[7]);

        results.push_back({
            columns[0],
            columns[1],
            average,
            0.0,
            0.0
        });

        if (columns[0] == "Serial") {
            serialTime = average;
        }
    }

    file.close();

    if (serialTime <= 0) {
        cerr << "Data Serial tidak ditemukan!" << endl;
        return 1;
    }

    for (auto &r : results) {
        if (r.method == "Serial") {
            r.speedup = 1.0;
            r.efficiency = 100.0;
            continue;
        }

        int processors = 1;

        if (r.method == "OpenMP" || r.method == "MPI") {
            processors = stoi(r.configuration);
        }

        r.speedup = serialTime / r.averageTime;
        r.efficiency = (r.speedup / processors) * 100.0;
    }

    cout << "\n============================================================\n";
    cout << "       ANALISIS KINERJA PARALLEL SORTING E-COMMERCE\n";
    cout << "============================================================\n";

    cout << fixed << setprecision(3);

    cout << left
         << setw(12) << "Metode"
         << setw(15) << "Konfigurasi"
         << setw(15) << "Waktu (ms)"
         << setw(15) << "Speedup"
         << "Efficiency\n";

    cout << string(72, '-') << endl;

    for (const auto &r : results) {
        cout << left
             << setw(12) << r.method
             << setw(15) << r.configuration
             << setw(15) << r.averageTime
             << setw(15) << r.speedup
             << r.efficiency << "%\n";
    }

    cout << string(72, '-') << endl;

    const Result *best = nullptr;

    for (const auto &r : results) {
        if (r.method != "Serial" &&
            (best == nullptr || r.averageTime < best->averageTime)) {
            best = &r;
        }
    }

    if (best != nullptr) {
        cout << "\nKinerja tercepat:\n";
        cout << best->method << " - " << best->configuration << endl;
        cout << "Waktu      : " << best->averageTime << " ms\n";
        cout << "Speedup    : " << best->speedup << "x\n";
        cout << "Efficiency : " << best->efficiency << "%\n";
    }

    cout << "\nAnalisis selesai.\n";

    return 0;
}
