#include <iostream>
#include <vector>
#include <omp.h>

int main() {
    const int N = 10;

    // A = [1..10], B = [11..20] (como en la imagen)
    std::vector<int> A(N), B(N), R(N);

    for (int i = 0; i < N; i++) {
        A[i] = i + 1;       // 1..10
        B[i] = i + 11;      // 11..20
    }

    // Forzar 2 hilos para que se vea la división del trabajo
    omp_set_num_threads(2);

    std::cout << "=== DEMO OpenMP: R[i] = A[i] + B[i] (N=10) ===\n";

    #pragma omp parallel
    {
        #pragma omp single
        std::cout << "Hilos usados en la region paralela: " << omp_get_num_threads() << "\n";
    }

    // Suma paralela + evidencia de qué hilo calculó cada índice
    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        R[i] = A[i] + B[i];

        #pragma omp critical
        std::cout << "tid=" << omp_get_thread_num()
                  << " calculo i=" << i
                  << " => " << A[i] << " + " << B[i] << " = " << R[i] << "\n";
    }

    std::cout << "\nResultado (A + B = R):\n";
    for (int i = 0; i < N; i++) {
        std::cout << "A[" << i << "]=" << A[i]
                  << "  B[" << i << "]=" << B[i]
                  << "  R[" << i << "]=" << R[i] << "\n";
    }

    // Verificación
    bool ok = true;
    for (int i = 0; i < N; i++) {
        if (R[i] != A[i] + B[i]) { ok = false; break; }
    }
    std::cout << (ok ? "\nResultado: OK \n" : "\nResultado: FAIL \n");

    return ok ? 0 : 1;
}
