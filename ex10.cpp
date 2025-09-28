// q10_hibrido_dot.cpp
#include <mpi.h>
#include <omp.h>
#include <iostream>
#include <vector>
#include <cstdlib>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 1;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N = (argc > 1 ? std::atoi(argv[1]) : (1 << 20));
    std::vector<float> v, w;
    if (rank == 0) {
        v.assign(N, 1.0f);
        w.assign(N, 2.0f);
    }

    int chunk = N / size; // esqueleto simples (N múltiplo de size)
    std::vector<float> vl(chunk), wl(chunk);
    //TODO: implementar o MPI_scatter para o vetor v
    MPI_Scatter(v.data(), chunk, MPI_FLOAT, vl.data(), chunk, MPI_FLOAT, 0, MPI_COMM_WORLD);


    //TODO: implementar o MPI_scatter para o vetor w
    MPI_Scatter(w.data(), chunk, MPI_FLOAT, wl.data(), chunk, MPI_FLOAT, 0, MPI_COMM_WORLD);

    double soma_local = 0.0;

    // TODO: paralelizar com OpenMP  e calcular soma_local 
    #pragma omp parallel for reduction(+:soma_local) 
    //TODO paralelize adequadamente esse loop
    for (int i = 0; i < chunk; i++) {
        
        soma_local += vl[i] * wl[i];
    }


    double soma_total = 0.0;
    // TODO implementar MPI_Reduce 
    MPI_Reduce(&soma_local, &soma_total, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);


    if (rank == 0) {
        std::cout << "dot = " << soma_total << "\n";
    }

    MPI_Finalize();
    return 0;
}