# Aula 1:

## Problemas de HPC (High Performance Computing - Computação de Alto Desempenho)


 Problemas Grandes | Problemas Intensivos | Combo : 
|-------------------|-----------------------|-------|
Uma quantidade de dados absurda, que não cabe em um computador de trabalho comum | Realiza cálculos complexos e demorados, demandando horas ou dias de processamento intensivo | às vezes o problema tem as duas características, uma grande quantia de dados e demanda cálculos intensivos


Compilação | Interpretação 
|----------|--------------|
C++ é compilado. O compilador traduz o programa para instruções que o processador executa sem intermediários | Python é interpretado, cada instrução é traduzida e executada em tempo real, o interpretador se comunica constantemente com o sistema operacional para solicitar e gerenciar os recursos necessários
| Possibilita otimizações avançadas (`-O2`, `-O3`, `-Ofast`).        | Simplicidade de desenvolvimento, mas menos eficiente. |
| O compilador traduz o programa inteiro para instruções de máquina. | Cada instrução é traduzida e executada em tempo real. |
| Executa direto no processador → mais rápido.                       | O interpretador conversa com o SO → overhead.         |




# Gerenciamento de memória

Em C++ voce tem controle explícito sobre alocação e liberação de memória. ISso permite otimizações especificas.

Em python a memória é gerenciada pelo garbage collector, que periodicamente pausa a execução para liberar memória não usada.

#Tipagem 
estática | dinâmica 
|----------|--------------|
os tipos de variáveis são conhecidos e verificados em tempo de compilação (C++) | Cada variável carrega consigo informações extras sobre o tipo em tempo de execução, o que gera sobrecarga (Python)

# Acesso a hardware e paralelismo 
C++ pode acessar diretamente recursos de hardware, instruções SIMD (Single Instruction, Multiple Data), paralelismo via OpenMP, CUDA, MPI.

Python depende de bibliotecas externas (NumPy, Numba ou PyTorch), que internamente usam C/C++ para ter desempenho.

# Overhead de estruturas internas

Em C++, uma lista (std::vecto) armazena elementos lado a lado, sem espaços entre eles na memória. 

Em Python, uma lista é um vetor de ponteiros para objetos, e cada objeto inclui metadados (tipo, referência, tamanho) causando maior consumo de memória e mais acessos indiretos


# Aula 2:

## Sistemas de HPC

![alt text](image.png)

Slurm: sistema para  gerenciamento de filas e recursos para cluster Linux

Especificações do slurm (variáveis) -> site da matéria Aula 2

####  SLURM – Exemplo de Script

    #!/bin/bash
    #SBATCH --job-name=teste
    #SBATCH --output=saida_%j.txt
    #SBATCH --nodes=1          # nº de nós
    #SBATCH --ntasks=1         # nº de processos MPI
    #SBATCH --cpus-per-task=4  # threads por processo (OpenMP)
    #SBATCH --mem=2G
    #SBATCH --time=00:05:00
    #SBATCH --partition=express
    

------------------------
    nodes = quantos computadores.
    ntasks = quantos processos MPI.
    cpus-per-task = threads por processo (OpenMP).
    partition = fila (ex.: express, gpu).



# Aula 3

| Nível   | Tamanho   | Latência  | Observação                       |
| ------- | --------- | --------- | -------------------------------- |
| **L1**  | ~32 KB    | ~1 ns     | Muito rápida, mas pequena.       |
| **L2**  | ~1 MB     | ~4 ns     | Intermediária.                   |
| **L3**  | ~10–20 MB | ~10–20 ns | Compartilhada entre núcleos.     |
| **RAM** | GBs       | ~100 ns   | Muito maior, mas bem mais lenta. |

### Princípio da Localidade

- Temporal: se foi acessado recentemente, provavelmente será usado de novo em breve. 

- Espacial: acessar dados vizinhos é mais eficiente (CPU traz blocos contíguos). Os dados são armazenados em ordem de linhas na memória (RAM e cache). O mais eficiente é percorrer as linhas (segue a organização física dos dados na memória), ou seja, em uma matriz Aik, trava-se i e muda k. (vai travar a linha e percorrer as colunas). Se percorrer coluna por coluna, cada acesso pula varios bytes e perder a chance de aproveitar o cache. 

- Exemplo: percorrer vetor em ordem → bom uso da cache.
- Percorrer coluna por coluna em matriz → ruim (acessos não contíguos).

## Overhead

- Custo extra de armazenamento.

### Tiling

- Técnica: dividir matriz em sub-blocos (tiles).

- Objetivo: fazer os blocos caberem na cache (L2).

#### Exemplo de multiplicação de matrizes:

- Versão ingênua → muitos acessos à RAM.

- Versão com tiling → blocos menores, reuso de cache.

### Exemplo prático (pseudo-código)

    for (int kk = 0; kk < N; kk += Bsize) {
        int kend = min(kk + Bsize, N);
        for (int i = 0; i < N; i++) {
            for (int k = kk; k < kend; k++) {
                C[i] += A[i] * B[k];
            }
        }
    }


    - Bsize: definido para caber na L2 (50–75%).
    Garante melhor reuso de memória → menos cache misses.


# Aula 4

### Heurística:

Regra prática para encontrar soluções boas (não necessariamente ótimas).

Muito usada em HPC para evitar buscas exaustivas.

| **Estratégia**      | **Descrição**                                     | **Exemplo**                                          |
| ------------------- | ------------------------------------------------- | ---------------------------------------------------- |
| **Força bruta**     | Testa todas as possibilidades                     | Busca exaustiva em grafos                            |
| **Gulosa**          | Escolhe sempre a melhor opção local               | Caminho mínimo escolhendo sempre a aresta mais curta |
| **Best First / A*** | Usa função heurística para guiar busca            | Grafos (A* com heurística de distância euclidiana)   |
| **Genéticos**       | Mutação + recombinação de soluções                | Otimização de layouts, logística                     |
| **Aleatória**       | Sorteia candidatos para escapar de mínimos locais | Random restart hill climbing                         |

##### Aleatoriedade em computação

- Pseudo-aleatória: números gerados por fórmulas determinísticas.

- Sempre existe padrão → por isso usamos seed.

- Garante reprodutibilidade em experimentos.
- O uso de aleatoriedade não garante eficiência. Pode inclusive aumentar o custo (mais iterações, soluções piores) se mal calibrada. A eficiência depende da implementação.

# Aula 5 - Programação Paralela em CPU (OpenMP) 

### Fork-join:

- Thread mestre cria workers (fork).

- Cada worker executa parte do trabalho.

- Final → sincronização (join).

## Paralelismo

| **De dados**                    | **De tarefas**                                           |
| ------------------------------- | -------------------------------------------------------- |
| Mesma operação em vários dados. | Tarefas independentes rodando em paralelo.               |
| Ex.: `c[i] = a[i] + b[i]`       | Ex.: uma thread lê arquivo, outra processa, outra grava. |

### Sintaxe básica
    #pragma omp parallel for
    for (int i=0; i<N; i++) {
        c[i] = a[i] + b[i];
    }

### Redução
    #pragma omp parallel for reduction(+:soma)
    for (int i=0; i<N; i++) soma += v[i]

### Scheduling

| **Static**                                | **Dynamic**                                   | **Guided**                                 |
| ----------------------------------------- | --------------------------------------------- | ------------------------------------------ |
| Divide em blocos fixos.                   | Blocos atribuídos sob demanda.                | Começa com blocos grandes, depois menores. |
| Baixa sobrecarga. Bom se custo é regular. | Maior overhead, mas bom para custo irregular. | Meio-termo entre overhead e balanceamento. |


# Aula 6 – Efeitos Colaterais do Paralelismo

### Race condition

- Quando várias threads atualizam a mesma variável sem coordenação.

- Resultado incorreto → condição de corrida.

### Exemplo com erro
    double soma = 0.0;
    #pragma omp parallel for
    for (int i=0; i<N; i++) soma += v[i]; // <- problema

### Solução com redução

    #pragma omp parallel for reduction(+:soma)

### Dependência de dados:

- Não é possível paralelizar um programa onde há dependência de dados. Ou seja, a iteração que está ocorrendo depender da iteração anterior.

#  Aula 7 – Programação Distribuída (MPI)

| **Ponto a ponto**             | **Coletiva**                                           |
| ----------------------------- | ------------------------------------------------------ |
| `MPI_Send`, `MPI_Recv`        | `MPI_Bcast`, `MPI_Scatter`, `MPI_Gather`, `MPI_Reduce` |
| Flexível, controle detalhado. | Simplifica quando todos os processos participam.       |

## Bloqueante vs não bloqueante

- Bloqueante: espera conclusão (MPI_Send, MPI_Recv).

- Não bloqueante: assíncrono (MPI_Isend, MPI_Irecv + MPI_Wait).

#### Exemplos: 

- Ping-pong: medir latência vs largura de banda.

- Token em anel: cada processo adiciona info e passa adiante.

- Alternância dinâmica: balanceamento de carga → workers pegam próxima tarefa livre.

# Aula 8 – Programação Híbrida (MPI + OpenMP)



### MPI
- inter-nó (processos, memória distribuída).

### OpenMP
- intra-nó (threads, memória compartilhada).

#### Combinação → aproveita cluster inteiro.

# Vantagens

- Menos processos MPI → menos troca de mensagens.

- Threads aproveitam melhor caches dentro de cada nó.

- Mais escalabilidade.




# Dicas:

ex 1) 3D com malha fina -> clássico INTENSIVO
métricas em janelas curtas -> INTENSIVO

Ex 2) 

# criação e preenchimento de vetor
    // =========================================
    // Função para gerar um vetor com valores aleatórios
    // =========================================
    vector<double> gerar_leituras(size_t tamanho) {
        // TODO: Criar um vetor de tamanho `tamanho`
        std::vector<double> vetor(tamanho);

        // TODO: Criar gerador de números aleatórios com seed fixa (ex: 42)
        std::mt19937 gerador(42); 

        // TODO: Definir distribuição entre 12.0 e 189.98
        std::uniform_real_distribution<double> dist(12.0, 189.98)
    

        // TODO: Preencher o vetor com números aleatórios
        for (size_t i = 0; i < vetor.size(); i++){
            vetor[i] = dist(gerador)
        }

        return vetor; // Substitua pelo vetor preenchido
    }

    
# Vetor como ponteiro 
    #include <vector>
    #include <random>
    using std::vector;

    // =========================================
    // Função para gerar leituras aleatórias
    // Preenche o vetor passado por referência
    // =========================================
    void gerar_leituras_ref(vector<double>& v) {
        // Criamos o gerador Mersenne Twister com seed fixa
        std::mt19937 gen(42);

        // Distribuição uniforme no intervalo [12.0, 189.98]
        std::uniform_real_distribution<double> dist(12.0, 189.98);

        // Percorremos o vetor pelo índice (sem auto)
        for (size_t i = 0; i < v.size(); i++) {
            v[i] = dist(gen);  // gera número e armazena direto no vetor
        }
    }


# Média móvel 

    // =========================================
    // Função para calcular a média móvel (passagem por valor)
    // =========================================
    vector<double> media_movel_por_valor(vector<double> dados, size_t K) {
        double soma =0;
        vector<double> resultado_medias;

        // TODO: Usar soma inicial dos K primeiros elementos
        for (size_t i = 0; i < dados.size() - K; i++){
            for (size_t j = i; j < (i+K); j++){
                soma += dados[j];
            }
            resultado_medias.push_back(soma/K)
        }; 
        // TODO: Atualizar soma a cada passo removendo o primeiro e adicionando o próximo


        // TODO: Retornar vetor com médias
        return resultado_medias;
    }

    // =========================================
    // Função para calcular a média móvel (passagem por referência)
    // =========================================
    vector<double> media_movel_por_referencia(const vector<double>& dados, size_t K) {
        // TODO: Mesma lógica da versão por valor
        // TODO: Não copiar o vetor original
        return {};
    }

    // =========================================
    // Função para calcular a média móvel (passagem por ponteiro)
    // =========================================
    vector<double> media_movel_por_ponteiro(const double* ptr, size_t N, size_t K) {
        // TODO: Implementar usando aritmética de ponteiros
        double soma =0;
        vector<double> resultado_medias;

        // TODO: Usar soma inicial dos K primeiros elementos
        for (size_t i = 0; i < N - K; i++){
            for (size_t j = i; j < (i+K); j++){
                soma += *(ptr + j);
            }
            resultado_medias.push_back(soma/K)
        }; 
        // TODO: Atualizar soma a cada passo removendo o primeiro e adicionando o próximo


        // TODO: Retornar vetor com médias
        return resultado_medias;
    }
    


    void produtoIngenuo(vector<double>& A, vector<double>& B, vector<double>& C, int N) {
    // TODO: loop i void produtoIngenuo(vector<double>& A, vector<double>& B, vector<double>& C, int N) {
    // TODO: loop i
        for (int i = 0 ; i <= N - 1 ; i ++ >){
            for (int k = 0 ; k < N ; k++){
                C[i] += A[i] * B[k];
            }
        }

    // TODO: loop k
    // TODO: C[i] += A[i] * B[k];
    }
    // TODO: loop k
    // TODO: C[i] += A[i] * B[k];
    }

## Referência - quando o vetor é passado com &. Não precisa fazer return, pois nao criamos um vetor novo.


        void produtoTiling(vector<double>& A, vector<double>& B, vector<double>& C, int N, int Bsize) {
        // Inicializa C uma única vez
        for (int i = 0; i < N; i++) {
            C[i] = 0.0;
        }

        // Loop externo: percorre B em blocos de tamanho Bsize
        for (int kk = 0; kk < N; kk += Bsize) {
            // Limite do bloco (cuida da "sobra" no final)
            int kend = min(kk + Bsize, N);
            
            // Para cada elemento de A (e C correspondente)...
            for (int i = 0; i < N; i++) {
                // ...percorrermos APENAS o bloco atual de B
                for (int k = kk; k < kend; k++) {
                    // A[i] * B[k] contribui para C[i]
                    C[i] += A[i] * B[k];
                }
            }
        }
        }

## Reordenação de loops + Flags de Otimização

# Tiling: 

Separar o vetor em blocos menores, para que caibam em L2 ou L1 - memórias mais recentes para serem acessadas.

Fazer variáveis temporarias significa guardar um valor em um registrador, entao é mais rápido acessá-la do que um valor que foi guardado diretamente na memória. 


# Simulado 


### 1 Tiling

O tiling melhora o desempenho porque organiza o acesso à memória de forma que os dados 
“fiquem mais tempo nas caches rápidas” e menos tempo sendo buscados na RAM.
Usar o tamanho da L2 é a prática comum porque ela oferece
o melhor equilíbrio entre capacidade e latência.

### Balanceamento de carga - OpenMP 

OpenMP → Paralelismo dentro de uma mesma máquina, com memória compartilhada.

MPI → Paralelismo entre várias máquinas, com memória distribuída e comunicação explícita por mensagens.


## Open MP 
- Schedule 
    - static: iterações homogêneas. Loop dividido em blocos fixo (divisão é sempre a mesma). 
        - Exemplo: loops onde todas iterações demandam o mesmo tempo. Somar dois vetores grandes.
    - dynamic: iterações imprevisíveis (irregulares). Atribuição sob demanda. Quando uma thread termina, pega o próximo bloco disponível (sem levar em consideração o tamanho).
        - Exemplo: processar tarefas diferentes com tempos/tamanhos diferentes. Processamento de imagens.
    - guided: iterações que diminuem o custo a cada iteração. Chunks começam grandes e vao diminuindo. Podem gerar overhead, pois no início é mais custoso, e no final menos. 
        - Exemplo: fatoração de números (8!). Números maiores são caros, enquanto os menores sao rápidos

## MPI 

- Ponto a ponto: A comunicação ocorre entre dois processos específicos: um envia e o outro recebe.

    - Como funciona no MPI:

        - MPI_Send (envia uma mensagem para um processo destino).

        - MPI_Recv (recebe uma mensagem de um processo origem).

Exemplo e uso: quanddo é necessario ter controle fino sobre quem fala com quem e em qual momento. 

    
- Coletiva: A comunicação envolve todos os processos (ou um grupo) ao mesmo tempo.

    Como funciona no MPI:
    Funções como:

        - MPI_Bcast → um processo envia a mesma mensagem para todos.

        - MPI_Scatter → um processo distribui partes diferentes de um vetor para cada processo.

        - MPI_Gather → coleta dados de todos em um só.

        - MPI_Reduce → combina dados de todos (ex: soma total).

Exempo e uso: conveniente quando todos os processo precisam participar da operação - por exemplo soma global de varias parciais.

Assim, enquanto a comunicação ponto-a-ponto é flexível e granular, permitindo desenhar padrões específicos de interação, a comunicação coletiva simplifica operações envolvendo todos os processos.




# códigos híbridos: MPI  e OpenMP

A principal vantagem de combinar MPI e OpenMP em um cluster de HPC é aproveitar dois níveis de paralelismo ao mesmo tempo, MPI divide o trabalho entre os diferentes nós do cluster (memória distribuída). O OpenMP divide o trabalho entre os núcleos de CPU dentro de cada nó usando thread(memória compartilhada).

Isso reduz o número de processos MPI, diminui o tráfego de mensagens, e melhora o uso da cache dos nós do cluster.  

Cluster - memória distribuída.
Thread - memória compartilhada (cada cozinheiro é uma thread)

MPI -> trabalha com clusters
OpenMP -> trabalha com threads


# Diferença entre passagem por valor, referência e ponteiro

Passagem por valor: há copia da variavel inteira na memória, o que pode ser mais demorado e custoso. Passagem por valor só é eficiente para variáveis pequenas. 
Referência: a função recebe um "apelido", então não há copia de memória. É necessário teer atenção, uma vez que qualquer modificação feita, pode alterar o valor inicial. 
Ponteiro: a função recebe o endereço da variável. A eficiência é parecida com a por referência. Atenção paraa o endereço da memória, pois ele pode estar nulo ou apontando para um endereçoo inválido.


#  Escalonamento e desempenho

## Escalonamento schedule

A escolha do escalonamento schedule pode afetar o desempenho, pois determina como as iterações de um loop devem ser distribuidas entre as threads. Por exemplo, se vamos rodar um código com iterações irregulares, mas escolhemos o schedule static, isso pode causar overhead, e um pior desempenho, por exemplo. 

## O que isso tem a ver com tiling (divisão de blocos de dados) para encaixar na cache?

Esse conceito se conecta ao tiling porque dividir as os dados em blocos também é uma forma de escalonamento, mas voltada para a hierarquia de memória. Ao quebrar os dados em blocos do tamanho adequado para caber na cache, garantimos que cada thread trabalhe em um conjunto de dados contíguos e reutilizáveis. Tanto o schedule quanto o tiling lidam com a divisão do trabalho, o primeiro com balanceamento de carga entre nós, o segundo com otimização da memória cache.


#  Tiling em produto vetorial


        // q07.cpp
        #include <iostream>
        #include <vector>
        #include <chrono>

        int main(int argc, char** argv) {
            int N = (argc > 1 ? std::atoi(argv[1]) : 1000000);
            int Bsize = (argc > 2 ? std::atoi(argv[2]) : 32768); // ajuste pensando na L2

            std::vector<float> A(N, 1.1f), B(N, 2.2f), C_naive(N, 0.0f), C_tile(N, 0.0f);

            // ===== Versão ingênua =====
            std::chrono::high_resolution_clock::time_point t0 = std::chrono::high_resolution_clock::now();
            // TODO: percorrer i=0..N-1 e preencher C_naive[i] = A[i] * B[i]
            for (int i = 0; i<N-1; i++){
                C_naive[i] = A[i] * B[i]
            }
            std::chrono::high_resolution_clock::time_point t1 = std::chrono::high_resolution_clock::now();

            // ===== Versão com tiling =====
            std::chrono::high_resolution_clock::time_point t2 = std::chrono::high_resolution_clock::now();
            // TODO: laço de blocos
            for (int kk = 0; kk < N; kk += Bsize) {
            // Limite do bloco (cuida da "sobra" no final)
            int kend = min(kk + Bsize, N);
            
            // Para cada elemento de A (e C correspondente)...
            for (int i = 0; i < N; i++) {
                // ...percorrermos APENAS o bloco atual de B
                for (int k = kk; k < kend; k++) {
                    // A[i] * B[k] contribui para C[i]
                    C[i] += A[i] * B[k];
                }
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

# Paralelização 

quando vamos fazer um codigo com paralelização, temos que indicar qual o schedule, numero de nos e variavel para reduction 

# compilar desse jeito!!!

- quando vai fazer schedule - rodar essa flag:

    g++ -O3 -fopenmp ex8.cpp -o ex8

- quando vai compilar com MPI:
    mpic++ -O3 ex9.cpp -o ex9


# ex 9 - MPI — Somas distribuídas
# ex 10 - Código híbrido MPI+OpenMP

- Prestar atenção: 
qual o tipo da variavel que eu estou completando o vetor
 MPI_Reduce(&soma_local, &soma_total, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

