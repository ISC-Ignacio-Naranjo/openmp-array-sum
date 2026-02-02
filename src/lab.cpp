#include <iostream>
#include <vector>
#include <random>
#include <omp.h>

int main() {
    const int N = 1000;
    std::vector<int> A(N), B(N), R(N);

    // Generación aleatoria
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, 100);

    for (int i = 0; i < N; i++) {
        A[i] = dist(gen);
        B[i] = dist(gen);
    }

    std::cout << "=== LAB OpenMP: R[i] = A[i] + B[i] (N=1000) ===\n";

    // Mostrar cuántos hilos se usan realmente dentro de región paralela
    #pragma omp parallel
    {
        #pragma omp single
        std::cout << "Hilos usados en la region paralela: " << omp_get_num_threads() << "\n";
    }

    // Suma paralela
    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        R[i] = A[i] + B[i];
    }

    // Muestra de resultados
    std::cout << "\nPrimeros 10 elementos (A + B = R):\n";
    for (int i = 0; i < 10; i++) {
        std::cout << "A[" << i << "]=" << A[i]
                  << "  B[" << i << "]=" << B[i]
                  << "  R[" << i << "]=" << R[i] << "\n";
    }

    // Verificación
    bool ok = true;
    for (int i = 0; i < N; i++) {
        if (R[i] != A[i] + B[i]) {
            ok = false;
            std::cout << "\nMismatch en i=" << i
                      << " (A+B=" << (A[i] + B[i]) << ", R=" << R[i] << ")\n";
            break;
        }
    }

    std::cout << (ok ? "\nResultado: OK \n" : "\nResultado: FAIL \n");
    return ok ? 0 : 1;
}
