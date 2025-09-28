// q09_mpi_soma.cpp
#include <mpi.h>
#include <iostream>
#include <vector>
#include <cstdlib>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 1;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N = (argc > 1 ? std::atoi(argv[1]) : (1 << 20));
    std::vector<int> v;
    if (rank == 0) {
        v.resize(N);
        for (int i = 0; i < N; i++) v[i] = i % 10;
    }

    // Assumimos N % size == 0 neste esqueleto
    int chunk = N / size;
    std::vector<int> local(chunk);

    // TODO dividir o vetor com  MPI scatter
    MPI_Scatter(v.data(), chunk, MPI_INT, local.data(), chunk, MPI_INT, 0, MPI_COMM_WORLD);

    long long soma_local = 0;
    // TODO: somar todos os elementos do vetor local[0..chunk-1] em soma_local
    for (int i = 0; i < chunk; i++){
        soma_local += local[i];
    }

    long long soma_total = 0;

    // TODO: implementar MPI Reduce
    MPI_Reduce(&soma_local, &soma_total, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        std::cout << "Soma total = " << soma_total << "\n";
    }

    MPI_Finalize();
    return 0;
}