#include <iostream>
#include <omp.h>

int main() {
    omp_set_num_threads(4);

    #pragma omp parallel
    {
        int thread_id = omp_get_thread_num();

        #pragma omp critical
        {
            std::cout << "Halo dari Thread "
                      << thread_id << std::endl;
        }
    }

    std::cout << "Jumlah thread: "
              << omp_get_max_threads() << std::endl;

    return 0;
}
