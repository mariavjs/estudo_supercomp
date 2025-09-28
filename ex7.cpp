// q07.cpp
#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>


int main(int argc, char** argv) {
    int N = (argc > 1 ? std::atoi(argv[1]) : 1000000);
    int Bsize = (argc > 2 ? std::atoi(argv[2]) : 32768); // ajuste pensando na L2

    std::vector<float> A(N, 1.1f), B(N, 2.2f), C_naive(N, 0.0f), C_tile(N, 0.0f);

    // ===== Versão ingênua =====
    std::chrono::high_resolution_clock::time_point t0 = std::chrono::high_resolution_clock::now();
    // TODO: percorrer i=0..N-1 e preencher C_naive[i] = A[i] * B[i]
    for (int i = 0; i<N-1; i++){
        C_naive[i] = A[i] * B[i];
    }
    std::chrono::high_resolution_clock::time_point t1 = std::chrono::high_resolution_clock::now();

    // ===== Versão com tiling =====
    std::chrono::high_resolution_clock::time_point t2 = std::chrono::high_resolution_clock::now();
    // TODO: laço de blocos
    for (int kk = 0; kk < N; kk += Bsize) {
    // Limite do bloco (cuida da "sobra" no final)
    int kend = std::min(kk + Bsize, N);

    
    // Para cada elemento de A (e C correspondente)...
    for (int i = 0; i < N; i++) {
        // ...percorrermos APENAS o bloco atual de B
        for (int k = kk; k < kend; k++) {
            // A[i] * B[k] contribui para C[i]
            C_tile[i] += A[i] * B[k];
        }
    }
}

    std::chrono::high_resolution_clock::time_point t3 = std::chrono::high_resolution_clock::now();

    double naive_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    double tile_ms  = std::chrono::duration<double, std::milli>(t3 - t2).count();

    std::cout << "N=" << N << " Bsize=" << Bsize
            << " naive_ms=" << naive_ms
            << " tile_ms="  << tile_ms << "\n";

    // TODO: validar (comparar C_naive vs C_tile)
    return 0;
}




