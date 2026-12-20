# Implementasi dan Analisis Kinerja Parallel Sorting pada Data Produk E-Commerce

## 1. Deskripsi Proyek

Proyek ini mengimplementasikan dan menganalisis kinerja algoritma Merge Sort pada data produk e-commerce menggunakan bahasa pemrograman C++.

Terdapat tiga pendekatan yang dibandingkan:

1. **Serial Merge Sort** – pengurutan menggunakan satu proses.
2. **OpenMP Merge Sort** – pengurutan paralel menggunakan beberapa thread.
3. **MPI Merge Sort** – pengurutan paralel menggunakan beberapa proses.

Seluruh data produk diurutkan berdasarkan harga, mulai dari harga termurah hingga termahal.

## 2. Atribut Data Produk

Setiap data produk memiliki enam atribut:

- ID produk
- Nama produk
- Kategori
- Harga
- Rating
- Stok

Data produk dibuat secara otomatis menggunakan generator dengan seed yang sama agar ketiga metode memperoleh data awal yang konsisten.

## 3. Teknologi yang Digunakan

- C++17
- OpenMP
- Open MPI
- Python
- Matplotlib
- Visual Studio Code

## 4. Struktur Proyek

```text
parallel-sorting-ecommerce/
├── .vscode/
│   └── c_cpp_properties.json
├── data/
├── results/
│   ├── grafik_efficiency.png
│   ├── grafik_speedup.png
│   ├── grafik_waktu.png
│   └── hasil_pengujian.csv
├── src/
│   ├── analysis.cpp
│   ├── check_mpi.cpp
│   ├── check_openmp.cpp
│   ├── generate_graphs.py
│   ├── mpi.cpp
│   ├── openmp.cpp
│   └── serial.cpp
├── serial
├── openmp
├── mpi
├── analysis
└── README.md
```

## 5. Kompilasi Program

### 5.1 Serial Merge Sort

```bash
clang++ -std=c++17 -O2 src/serial.cpp -o serial
```

### 5.2 OpenMP Merge Sort

```bash
clang++ -std=c++17 -O2 \
-Xpreprocessor -fopenmp \
-I/opt/homebrew/opt/libomp/include \
-L/opt/homebrew/opt/libomp/lib \
src/openmp.cpp -lomp -o openmp
```

### 5.3 MPI Merge Sort

```bash
mpic++ -std=c++17 -O2 src/mpi.cpp -o mpi
```

## 6. Menjalankan Program

Jumlah data yang digunakan dalam pengujian utama adalah 100.000 produk.

### 6.1 Serial

```bash
./serial 100000
```

### 6.2 OpenMP

Pengujian menggunakan dua dan empat thread.

```bash
./openmp 100000 2
./openmp 100000 4
```

### 6.3 MPI

Pengujian menggunakan dua dan empat proses.

```bash
mpirun -np 2 ./mpi 100000
mpirun -np 4 ./mpi 100000
```

## 7. Analisis Kinerja

Program analisis digunakan untuk menghitung waktu rata-rata, speedup, dan efficiency berdasarkan data pengujian.

Kompilasi dan jalankan:

```bash
clang++ -std=c++17 -O2 src/analysis.cpp -o analysis
./analysis
```

Rumus yang digunakan:

**Speedup**

S = T_serial / T_parallel

**Efficiency**

E = (Speedup / P) × 100%

Keterangan:

- T_serial: waktu eksekusi metode serial.
- T_parallel: waktu eksekusi metode paralel.
- P: jumlah thread atau proses yang digunakan.

## 8. Pembuatan Grafik

Pembuatan grafik menggunakan Python dan Matplotlib.

Aktifkan virtual environment:

```bash
source .venv/bin/activate
```

Jalankan program:

```bash
python src/generate_graphs.py
```

Hasil grafik disimpan pada folder `results/`, yaitu:

1. `grafik_waktu.png`
2. `grafik_speedup.png`
3. `grafik_efficiency.png`

## 9. Hasil Pengujian

Data hasil pengujian disimpan dalam file:

`results/hasil_pengujian.csv`

Pengujian dilakukan sebanyak lima kali untuk setiap konfigurasi, kemudian dihitung nilai rata-ratanya.

Program juga melakukan validasi untuk memastikan data berhasil diurutkan berdasarkan harga dan seluruh atribut produk tetap sesuai.

## 10. Kesimpulan Singkat

Proyek ini membandingkan implementasi Serial Merge Sort, OpenMP Merge Sort, dan MPI Merge Sort pada data produk e-commerce. Hasil pengujian digunakan untuk mengetahui perbedaan waktu eksekusi, speedup, dan efficiency dari setiap konfigurasi. Dengan demikian, kinerja pendekatan paralel dapat dianalisis berdasarkan jumlah thread dan proses yang digunakan.