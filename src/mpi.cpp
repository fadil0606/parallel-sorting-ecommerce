#include <iostream>
#include <vector>
#include <string>
#include <cstring>
#include <random>
#include <iomanip>
#include <algorithm>
#include <stdexcept>
#include <cstddef>
#include <mpi.h>

using namespace std;

struct Product {
    int id;
    char name[64];
    char category[32];
    double price;
    double rating;
    int stock;
};

const char* PRODUCT_NAMES[] = {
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

const char* PRODUCT_CATEGORIES[] = {
    "Elektronik",
    "Aksesoris",
    "Komputer",
    "Audio",
    "Gadget"
};

Product createProduct(
    int id,
    const char* name,
    const char* category,
    double price,
    double rating,
    int stock
) {
    Product p{};

    p.id = id;
    strncpy(p.name, name, sizeof(p.name) - 1);
    strncpy(p.category, category, sizeof(p.category) - 1);
    p.price = price;
    p.rating = rating;
    p.stock = stock;

    return p;
}

vector<Product> generateProducts(int total) {
    vector<Product> products;
    products.reserve(total);

    mt19937 generator(12345);

    uniform_int_distribution<int> nameDist(0, 9);
    uniform_int_distribution<int> categoryDist(0, 4);
    uniform_int_distribution<int> priceDist(50000, 15000000);
    uniform_real_distribution<double> ratingDist(3.0, 5.0);
    uniform_int_distribution<int> stockDist(1, 100);

    for (int i = 0; i < total; i++) {
        int nameIndex = nameDist(generator);
        int categoryIndex = categoryDist(generator);
        int price = priceDist(generator);
        double rating = ratingDist(generator);
        int stock = stockDist(generator);

        products.push_back(createProduct(
            i + 1,
            PRODUCT_NAMES[nameIndex],
            PRODUCT_CATEGORIES[categoryIndex],
            price,
            rating,
            stock
        ));
    }

    return products;
}

void merge(vector<Product>& data, int left, int mid, int right) {
    vector<Product> temp;
    temp.reserve(right - left + 1);

    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        if (data[i].price <= data[j].price) {
            temp.push_back(data[i++]);
        } else {
            temp.push_back(data[j++]);
        }
    }

    while (i <= mid) {
        temp.push_back(data[i++]);
    }

    while (j <= right) {
        temp.push_back(data[j++]);
    }

    for (int k = 0; k < static_cast<int>(temp.size()); k++) {
        data[left + k] = temp[k];
    }
}

void mergeSort(vector<Product>& data, int left, int right) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    mergeSort(data, left, mid);
    mergeSort(data, mid + 1, right);

    merge(data, left, mid, right);
}

// Menggabungkan bagian data yang sudah terurut dari setiap proses MPI.
vector<Product> mergeProcessResults(
    const vector<Product>& gathered,
    const vector<int>& counts,
    const vector<int>& displacements,
    int processCount,
    int totalProducts
) {
    vector<Product> result;
    result.reserve(totalProducts);

    vector<int> positions(processCount, 0);

    while (static_cast<int>(result.size()) < totalProducts) {
        int bestProcess = -1;

        for (int p = 0; p < processCount; p++) {
            if (positions[p] >= counts[p]) {
                continue;
            }

            int currentIndex = displacements[p] + positions[p];

            if (bestProcess == -1) {
                bestProcess = p;
            } else {
                int bestIndex =
                    displacements[bestProcess] +
                    positions[bestProcess];

                if (gathered[currentIndex].price <
                    gathered[bestIndex].price) {
                    bestProcess = p;
                }
            }
        }

        if (bestProcess == -1) {
            break;
        }

        int selectedIndex =
            displacements[bestProcess] +
            positions[bestProcess];

        result.push_back(gathered[selectedIndex]);
        positions[bestProcess]++;
    }

    return result;
}

bool isSorted(const vector<Product>& products) {
    for (int i = 1; i < static_cast<int>(products.size()); i++) {
        if (products[i - 1].price > products[i].price) {
            return false;
        }
    }

    return true;
}

// Memeriksa urutan, kelengkapan ID, dan keutuhan atribut produk.
bool validateProducts(
    const vector<Product>& sortedProducts,
    const vector<Product>& originalProducts
) {
    if (sortedProducts.size() != originalProducts.size()) {
        return false;
    }

    vector<bool> seen(originalProducts.size(), false);

    for (const Product& p : sortedProducts) {
        if (p.id < 1 ||
            p.id > static_cast<int>(originalProducts.size())) {
            return false;
        }

        int index = p.id - 1;

        if (seen[index]) {
            return false;
        }

        seen[index] = true;

        const Product& original = originalProducts[index];

        if (p.id != original.id ||
            strcmp(p.name, original.name) != 0 ||
            strcmp(p.category, original.category) != 0 ||
            p.price != original.price ||
            p.rating != original.rating ||
            p.stock != original.stock) {
            return false;
        }
    }

    return isSorted(sortedProducts);
}

void displayProducts(const vector<Product>& products, int limit) {
    cout << left
         << setw(6) << "ID"
         << setw(25) << "Nama Produk"
         << setw(18) << "Kategori"
         << setw(16) << "Harga"
         << setw(10) << "Rating"
         << setw(8) << "Stok" << endl;

    cout << string(83, '-') << endl;

    int total = min(
        static_cast<int>(products.size()),
        limit
    );

    for (int i = 0; i < total; i++) {
        const Product& p = products[i];

        cout << left
             << setw(6) << p.id
             << setw(25) << p.name
             << setw(18) << p.category
             << "Rp" << setw(14)
             << fixed << setprecision(0) << p.price
             << setw(10)
             << fixed << setprecision(2) << p.rating
             << setw(8) << p.stock << endl;
    }
}

int main(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);

    int rank, processCount;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &processCount);

    int totalProducts = 100000;

    // Root Process membaca jumlah produk.
    if (rank == 0 && argc > 1) {
        try {
            string input = argv[1];
            size_t position = 0;

            int value = stoi(input, &position);

            if (position != input.size() || value <= 0) {
                throw invalid_argument("Jumlah produk tidak valid");
            }

            totalProducts = value;
        } catch (...) {
            cerr << "Jumlah produk tidak valid." << endl;
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
    }

    // Membagikan jumlah produk kepada seluruh proses.
    MPI_Bcast(
        &totalProducts,
        1,
        MPI_INT,
        0,
        MPI_COMM_WORLD
    );

    // Membuat MPI Datatype sesuai struktur Product.
    Product sample{};

    int blockLengths[6] = {
        1,
        64,
        32,
        1,
        1,
        1
    };

    MPI_Aint offsets[6];
    MPI_Aint baseAddress;

    MPI_Get_address(&sample, &baseAddress);
    MPI_Get_address(&sample.id, &offsets[0]);
    MPI_Get_address(&sample.name, &offsets[1]);
    MPI_Get_address(&sample.category, &offsets[2]);
    MPI_Get_address(&sample.price, &offsets[3]);
    MPI_Get_address(&sample.rating, &offsets[4]);
    MPI_Get_address(&sample.stock, &offsets[5]);

    for (int i = 0; i < 6; i++) {
        offsets[i] -= baseAddress;
    }

    MPI_Datatype types[6] = {
        MPI_INT,
        MPI_CHAR,
        MPI_CHAR,
        MPI_DOUBLE,
        MPI_DOUBLE,
        MPI_INT
    };

    MPI_Datatype rawProductType;
    MPI_Datatype MPI_PRODUCT;

    MPI_Type_create_struct(
        6,
        blockLengths,
        offsets,
        types,
        &rawProductType
    );

    // Menyesuaikan ukuran record dengan sizeof(Product).
    MPI_Type_create_resized(
        rawProductType,
        0,
        sizeof(Product),
        &MPI_PRODUCT
    );

    MPI_Type_commit(&MPI_PRODUCT);
    MPI_Type_free(&rawProductType);

    // Root Process membuat seluruh data produk.
    vector<Product> allProducts;

    if (rank == 0) {
        allProducts = generateProducts(totalProducts);
    }

    // Membagi jumlah produk secara merata.
    vector<int> counts(processCount);
    vector<int> displacements(processCount);

    int base = totalProducts / processCount;
    int remainder = totalProducts % processCount;
    int offset = 0;

    for (int i = 0; i < processCount; i++) {
        counts[i] = base + (i < remainder ? 1 : 0);
        displacements[i] = offset;
        offset += counts[i];
    }

    vector<Product> localProducts(counts[rank]);

    // Memulai pengukuran waktu.
    MPI_Barrier(MPI_COMM_WORLD);
    double startTime = MPI_Wtime();

    // Membagikan data produk kepada setiap proses.
    MPI_Scatterv(
        rank == 0 ? allProducts.data() : nullptr,
        counts.data(),
        displacements.data(),
        MPI_PRODUCT,
        localProducts.data(),
        counts[rank],
        MPI_PRODUCT,
        0,
        MPI_COMM_WORLD
    );

    // Setiap proses mengurutkan bagian datanya sendiri.
    mergeSort(
        localProducts,
        0,
        static_cast<int>(localProducts.size()) - 1
    );

    // Menyiapkan tempat untuk mengumpulkan hasil.
    vector<Product> gatheredProducts;

    if (rank == 0) {
        gatheredProducts.resize(totalProducts);
    }

    // Mengumpulkan hasil pengurutan setiap proses.
    MPI_Gatherv(
        localProducts.data(),
        counts[rank],
        MPI_PRODUCT,
        rank == 0 ? gatheredProducts.data() : nullptr,
        counts.data(),
        displacements.data(),
        MPI_PRODUCT,
        0,
        MPI_COMM_WORLD
    );

    // Root Process menggabungkan semua bagian terurut.
    if (rank == 0) {
        vector<Product> finalProducts = mergeProcessResults(
            gatheredProducts,
            counts,
            displacements,
            processCount,
            totalProducts
        );

        double endTime = MPI_Wtime();

        bool valid = validateProducts(
            finalProducts,
            allProducts
        );

        cout << "\n==========================================" << endl;
        cout << "   PARALLEL SORTING - E-COMMERCE" << endl;
        cout << "             MPI MERGE SORT" << endl;
        cout << "==========================================" << endl;

        cout << "\nJumlah produk : " << totalProducts << endl;
        cout << "Jumlah proses : " << processCount << endl;

        cout << "\nData produk sebelum diurutkan:" << endl;
        displayProducts(allProducts, 10);

        cout << "\nData produk setelah diurutkan:" << endl;
        displayProducts(finalProducts, 10);

        cout << "\n==========================================" << endl;
        cout << "          HASIL PENGUJIAN" << endl;
        cout << "==========================================" << endl;

        cout << "Jumlah produk     : " << totalProducts << endl;
        cout << "Metode            : MPI Merge Sort" << endl;
        cout << "Jumlah proses     : " << processCount << endl;
        cout << "Kriteria sorting  : Harga termurah ke termahal" << endl;

        cout << "Execution Time    : "
             << fixed << setprecision(3)
             << (endTime - startTime) * 1000
             << " ms" << endl;

        cout << "Validasi sorting  : "
             << (valid ? "BERHASIL" : "GAGAL") << endl;

        cout << "==========================================" << endl;
    }

    MPI_Type_free(&MPI_PRODUCT);
    MPI_Finalize();

    return 0;
}
