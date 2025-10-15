/*Exercício 3 — Expressão Vetorial
Implemente a expressão: a[i] = x[i]^2 + y[i]^2 + z[i]^2 para vetores de tamanho 1.000.000.
a) Faça a versão sequencial.
b) Paralelize com #pragma omp parallel for schedule(static).
c) Mostre o tempo total de execução em cada versão.*/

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

    // Inicialização dos vetores
    for (int i = 0; i < N; i++) {
        x[i] = 1.0;
        y[i] = 2.0;
        z[i] = 3.0;
    }

    // ==============================
    // a) Versão sequencial
    // ==============================
    double t_inicio_seq = omp_get_wtime();

    for (int i = 0; i < N; i++) {
        a[i] = x[i]*x[i] + y[i]*y[i] + z[i]*z[i];
    }

    double t_fim_seq = omp_get_wtime();
    double tempo_seq = t_fim_seq - t_inicio_seq;

    cout << "Tempo sequencial: " << tempo_seq << " segundos" << endl;

    // ==============================
    // b) Versão paralela
    // ==============================
    double t_inicio_par = omp_get_wtime();

    #pragma omp parallel for schedule(static) num_threads(4)
    for (int i = 0; i < N; i++) {
        a[i] = x[i]*x[i] + y[i]*y[i] + z[i]*z[i];
    }

    double t_fim_par = omp_get_wtime();
    double tempo_par = t_fim_par - t_inicio_par;

    cout << "Tempo paralelo:   " << tempo_par << " segundos" << endl;

    // ==============================
    // Verificação simples
    // ==============================
    cout << "Exemplo de resultado a[0] = " << a[0] << endl;

    // Libera memória
    delete[] x;
    delete[] y;
    delete[] z;
    delete[] a;

    return 0;
}


