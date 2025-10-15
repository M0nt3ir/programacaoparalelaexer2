/*Exercício 4 — Medindo tempo por thread
Adapte o código do exercício anterior para:
a) Medir e exibir o tempo total de execução.
b) Medir e exibir o tempo gasto por cada thread.
c) Mostrar quantas threads foram utilizadas no cálculo.
*/

#include <iostream>
#include <omp.h>
#include <cmath>
using namespace std;

int main() {
    const int N = 1000000; // 1 milhão de elementos
    double *x = new double[N];
    double *y = new double[N];
    double *z = new double[N];
    double *a = new double[N];

    // Inicializa os vetores
    for (int i = 0; i < N; i++) {
        x[i] = 1.0;
        y[i] = 2.0;
        z[i] = 3.0;
    }

    // ==============================
    // a) Tempo total de execução
    // ==============================
    double inicio_total = omp_get_wtime();

    // Vetor para armazenar tempo por thread
    double tempos[100] = {0}; // suporta até 100 threads

    #pragma omp parallel
    {
        int id = omp_get_thread_num();
        double inicio_thread = omp_get_wtime();

        #pragma omp for schedule(static)
        for (int i = 0; i < N; i++) {
            a[i] = x[i]*x[i] + y[i]*y[i] + z[i]*z[i];
        }

        double fim_thread = omp_get_wtime();
        tempos[id] = fim_thread - inicio_thread; // salva o tempo gasto pela thread
    }

    double fim_total = omp_get_wtime();
    double tempo_total = fim_total - inicio_total;

    // ==============================
    // c) Mostrar número de threads
    // ==============================
    int num_threads = 0;
    #pragma omp parallel
    {
        #pragma omp single
        num_threads = omp_get_num_threads();
    }

    cout << "\nNúmero de threads utilizadas: " << num_threads << endl;
    cout << "Tempo total de execução: " << tempo_total << " segundos" << endl;

    // ==============================
    // b) Exibir tempo por thread
    // ==============================
    cout << "\nTempo gasto por cada thread:" << endl;
    for (int i = 0; i < num_threads; i++) {
        cout << "Thread " << i << ": " << tempos[i] << " segundos" << endl;
    }

    // Verificação de exemplo
    cout << "\nExemplo de resultado a[0] = " << a[0] << endl;

    // Libera memória
    delete[] x;
    delete[] y;
    delete[] z;
    delete[] a;

    return 0;
}
