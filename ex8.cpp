#include <iostream>
#include <vector>
#include <random>
#include <omp.h>

static bool eh_primo(unsigned int numero) {
    if (numero < 2) return false;                // menores que 2 não são primos
    if (numero % 2 == 0) return numero == 2;     // múltiplos de 2 só são primos se forem o próprio 2

    // Testa apenas divisores ímpares até a raiz quadrada do número
    unsigned int divisor = 3;
    while (divisor * divisor <= numero) {
        if (numero % divisor == 0) return false; // achou divisor → não é primo
        divisor += 2;                            // incrementa de 2 em 2 → só ímpares
    }
    return true;
}

int main(int argc, char** argv) {
    int N = (argc > 1 ? std::atoi(argv[1]) : 500000);
    unsigned seed = (argc > 2 ? (unsigned)std::atoi(argv[2]) : 123u);

    std::vector<unsigned> v(N);
    std::mt19937 rng(seed);
    std::uniform_int_distribution<unsigned> U(1u, 5000000u);
    for (int i = 0; i < N; i++) v[i] = U(rng);

    long long total_primos = 0;
    double t0 = omp_get_wtime();
 
    #pragma omp parallel for reduction(+:total_primos) schedule(dynamic)
    //TODO paralelize adequadamente esse loop
    for (int i = 0; i < N; i++) {
        // TODO: se for primo, incrementa a lista de primos
        if (eh_primo(v[i])){
            total_primos+=1;
        }

    }

    double t1 = omp_get_wtime();
    std::cout << "N=" << N << " primos=" << total_primos
            << " tempo_s=" << (t1 - t0) << "\n";
    return 0;
}