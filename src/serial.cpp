
#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <iomanip>

using namespace std;
using namespace chrono;

// ==========================================
// 1. STRUKTUR DATA PRODUK
// ==========================================

struct Product {
    int id;
    string name;
    string category;
    double price;
    double rating;
    int stock;
};

// ==========================================
// 2. MEMBUAT DATA PRODUK OTOMATIS
// ==========================================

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

// ==========================================
// 3. FUNGSI MERGE
// ==========================================

void merge(vector<Product>& products,
           int left,
           int mid,
           int right) {

    vector<Product> temp;

    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {

        if (products[i].price <= products[j].price) {
            temp.push_back(products[i]);
            i++;
        }
        else {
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

// ==========================================
// 4. ALGORITMA MERGE SORT
// ==========================================

void mergeSort(vector<Product>& products,
               int left,
               int right) {

    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    mergeSort(products, left, mid);

    mergeSort(products, mid + 1, right);

    merge(products, left, mid, right);
}

// ==========================================
// 5. MENAMPILKAN DATA PRODUK
// ==========================================

void displayProducts(const vector<Product>& products,
                     int limit) {

    cout << left
         << setw(6) << "ID"
         << setw(25) << "Nama Produk"
         << setw(18) << "Kategori"
         << setw(16) << "Harga"
         << setw(10) << "Rating"
         << setw(8) << "Stok"
         << endl;

    cout << string(83, '-') << endl;

    int total = min(static_cast<int>(products.size()), limit);

    for (int i = 0; i < total; i++) {

        cout << left
             << setw(6) << products[i].id
             << setw(25) << products[i].name
             << setw(18) << products[i].category
             << "Rp" << setw(14)
             << fixed << setprecision(0)
             << products[i].price
             << setw(10) << fixed << setprecision(2)
             << products[i].rating
             << setw(8) << products[i].stock
             << endl;
    }
}

// ==========================================
// 6. MEMERIKSA HASIL PENGURUTAN
// ==========================================

bool isSorted(const vector<Product>& products) {

    for (int i = 1; i < static_cast<int>(products.size()); i++) {

        if (products[i - 1].price > products[i].price) {
            return false;
        }
    }

    return true;
}

// ==========================================
// 7. PROGRAM UTAMA
// ==========================================

int main(int argc, char* argv[]) {

    int totalProducts = 100000;

    if (argc > 1) {
        try {
            string input = argv[1];
            size_t pos = 0;

            int requested = stoi(input, &pos);

            if (pos != input.size() || requested <= 0) {
                throw invalid_argument("Jumlah data harus positif.");
            }

            totalProducts = requested;
        }
        catch (...) {
            cerr << "Input jumlah produk tidak valid." << endl;
            cerr << "Contoh: ./serial 100000" << endl;
            return 1;
        }
    }

    cout << "\n==========================================" << endl;
    cout << "   PARALLEL SORTING - E-COMMERCE" << endl;
    cout << "          SERIAL MERGE SORT" << endl;
    cout << "==========================================" << endl;

    cout << "\nJumlah produk: "
         << totalProducts << endl;

    // Membuat data produk
    vector<Product> products = generateProducts(totalProducts);

    cout << "\nData produk sebelum diurutkan:" << endl;
    displayProducts(products, 10);

    // Mengukur waktu pengurutan
    auto start = high_resolution_clock::now();

    mergeSort(products, 0, static_cast<int>(products.size()) - 1);

    auto finish = high_resolution_clock::now();

    double executionTime =
        duration<double, milli>(finish - start).count();

    // Memeriksa hasil
    bool valid = isSorted(products);

    cout << "\n==========================================" << endl;
    cout << "          HASIL PENGURUTAN" << endl;
    cout << "==========================================" << endl;

    displayProducts(products, 10);

    cout << "\n==========================================" << endl;
    cout << "          HASIL PENGUJIAN" << endl;
    cout << "==========================================" << endl;

    cout << "Jumlah produk     : " << totalProducts << endl;

    cout << "Metode            : Serial Merge Sort" << endl;

    cout << "Kriteria sorting  : Harga termurah ke termahal" << endl;

    cout << "Execution Time    : "
         << fixed << setprecision(3)
         << executionTime << " ms" << endl;

    cout << "Validasi sorting  : "
         << (valid ? "BERHASIL" : "GAGAL") << endl;

    cout << "==========================================" << endl;

    return valid ? 0 : 1;
}
