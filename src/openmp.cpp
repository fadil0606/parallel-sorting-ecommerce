
#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <iomanip>
#include <algorithm>
#include <stdexcept>
#include <omp.h>

using namespace std;
using namespace chrono;

// 1. Struktur data produk
struct Product {
    int id;
    string name;
    string category;
    double price;
    double rating;
    int stock;
};

// 2. Membuat data produk
vector<Product> generateProducts(int total) {
    vector<Product> products;

    string names[] = {
        "Laptop ASUS",
        "Mouse Logitech",
        "Keyboard Mechanical",
        "Monitor Samsung",
        "Headset JBL",
        "Smartphone Samsung",
        "Tablet Xiaomi",
        "Smartwatch Apple",
        "Speaker Bluetooth",
        "Webcam Logitech"
    };

    string categories[] = {
        "Elektronik",
        "Aksesoris",
        "Komputer",
        "Audio",
        "Gadget"
    };

    mt19937 generator(12345);
    uniform_int_distribution<int> nameDist(0, 9);
    uniform_int_distribution<int> categoryDist(0, 4);
    uniform_int_distribution<int> priceDist(50000, 15000000);
    uniform_real_distribution<double> ratingDist(3.0, 5.0);
    uniform_int_distribution<int> stockDist(1, 100);

    for (int i = 0; i < total; i++) {
        Product product;

        product.id = i + 1;
        product.name = names[nameDist(generator)];
        product.category = categories[categoryDist(generator)];
        product.price = priceDist(generator);
        product.rating = ratingDist(generator);
        product.stock = stockDist(generator);

        products.push_back(product);
    }

    return products;
}

// 3. Menggabungkan dua bagian data
void merge(vector<Product>& products, int left, int mid, int right) {
    vector<Product> temp;

    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        if (products[i].price <= products[j].price) {
            temp.push_back(products[i]);
            i++;
        } else {
            temp.push_back(products[j]);
            j++;
        }
    }

    while (i <= mid) {
        temp.push_back(products[i]);
        i++;
    }

    while (j <= right) {
        temp.push_back(products[j]);
        j++;
    }

    for (int k = 0; k < static_cast<int>(temp.size()); k++) {
        products[left + k] = temp[k];
    }
}

// 4. Merge Sort paralel menggunakan OpenMP
void parallelMergeSort(vector<Product>& products, int left, int right, int depth = 0) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    // Membagi pekerjaan menjadi dua bagian paralel
    if (depth < 4) {
        #pragma omp parallel sections
        {
            #pragma omp section
            parallelMergeSort(products, left, mid, depth + 1);

            #pragma omp section
            parallelMergeSort(products, mid + 1, right, depth + 1);
        }
    } else {
        // Jika sudah cukup dalam, lanjutkan secara berurutan
        parallelMergeSort(products, left, mid, depth + 1);
        parallelMergeSort(products, mid + 1, right, depth + 1);
    }

    merge(products, left, mid, right);
}

// 5. Menampilkan data produk
void displayProducts(const vector<Product>& products, int limit) {
    cout << left
         << setw(6) << "ID"
         << setw(25) << "Nama Produk"
         << setw(18) << "Kategori"
         << setw(16) << "Harga"
         << setw(10) << "Rating"
         << setw(8) << "Stok" << endl;

    cout << string(83, '-') << endl;

    int total = min(static_cast<int>(products.size()), limit);

    for (int i = 0; i < total; i++) {
        cout << left
             << setw(6) << products[i].id
             << setw(25) << products[i].name
             << setw(18) << products[i].category
             << "Rp" << setw(14)
             << fixed << setprecision(0) << products[i].price
             << setw(10) << fixed << setprecision(2) << products[i].rating
             << setw(8) << products[i].stock << endl;
    }
}

// 6. Memeriksa hasil pengurutan
bool isSorted(const vector<Product>& products) {
    for (int i = 1; i < static_cast<int>(products.size()); i++) {
        if (products[i - 1].price > products[i].price) {
            return false;
        }
    }

    return true;
}

// 7. Program utama
int main(int argc, char* argv[]) {
    int totalProducts = 100000;
    int threadCount = 4;

    // Mengatur jumlah data produk
    if (argc > 1) {
        try {
            string input = argv[1];
            size_t pos = 0;
            int requested = stoi(input, &pos);

            if (pos != input.size() || requested <= 0) {
                throw invalid_argument("Jumlah data tidak valid.");
            }

            totalProducts = requested;
        } catch (...) {
            cerr << "Input jumlah produk tidak valid." << endl;
            return 1;
        }
    }

    // Mengatur jumlah thread
    if (argc > 2) {
        try {
            string input = argv[2];
            size_t pos = 0;
            int requested = stoi(input, &pos);

            if (pos != input.size() || requested <= 0) {
                throw invalid_argument("Jumlah thread tidak valid.");
            }

            threadCount = requested;
        } catch (...) {
            cerr << "Input jumlah thread tidak valid." << endl;
            return 1;
        }
    }

    omp_set_dynamic(0);
    omp_set_num_threads(threadCount);

    cout << "\n==========================================" << endl;
    cout << "   PARALLEL SORTING - E-COMMERCE" << endl;
    cout << "          OPENMP MERGE SORT" << endl;
    cout << "==========================================" << endl;

    cout << "\nJumlah produk : " << totalProducts << endl;
    cout << "Jumlah thread : " << threadCount << endl;

    vector<Product> products = generateProducts(totalProducts);

    cout << "\nData produk sebelum diurutkan:" << endl;
    displayProducts(products, 10);

    // Mengukur waktu pengurutan
    auto start = high_resolution_clock::now();

    parallelMergeSort(
        products,
        0,
        static_cast<int>(products.size()) - 1
    );

    auto finish = high_resolution_clock::now();

    double executionTime =
        duration<double, milli>(finish - start).count();

    bool valid = isSorted(products);

    cout << "\n==========================================" << endl;
    cout << "          HASIL PENGURUTAN" << endl;
    cout << "==========================================" << endl;

    displayProducts(products, 10);

    cout << "\n==========================================" << endl;
    cout << "          HASIL PENGUJIAN" << endl;
    cout << "==========================================" << endl;

    cout << "Jumlah produk     : " << totalProducts << endl;
    cout << "Metode            : OpenMP Merge Sort" << endl;
    cout << "Jumlah thread     : " << threadCount << endl;
    cout << "Kriteria sorting  : Harga termurah ke termahal" << endl;

    cout << "Execution Time    : "
         << fixed << setprecision(3)
         << executionTime << " ms" << endl;

    cout << "Validasi sorting  : "
         << (valid ? "BERHASIL" : "GAGAL") << endl;

    cout << "==========================================" << endl;

    return valid ? 0 : 1;
}
