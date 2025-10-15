/*Exercício 5 — Escalonamento
Use novamente o cálculo de a[i] = x[i]^2 + y[i]^2 + z[i]^2, mas:
a) Execute com schedule(static) e schedule(dynamic, 1000).
b) Compare os tempos em diferentes quantidades de threads (2, 4, 8).
c) Explique em quais situações static e dynamic são mais adequados.*/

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

    // Inicializa vetores
    for (int i = 0; i < N; i++) {
        x[i] = 1.0;
        y[i] = 2.0;
        z[i] = 3.0;
    }

    // Testar com 2, 4 e 8 threads
    int thread_counts[] = {2, 4, 8};

    for (int t = 0; t < 3; t++) {
        int num_threads = thread_counts[t];
        omp_set_num_threads(num_threads);

        cout << "\n==============================================" << endl;
        cout << "Executando com " << num_threads << " threads" << endl;
        cout << "==============================================" << endl;

        // -------------------------------
        // schedule(static)
        // -------------------------------
        double inicio_static = omp_get_wtime();

        #pragma omp parallel for schedule(static)
        for (int i = 0; i < N; i++) {
            a[i] = x[i]*x[i] + y[i]*y[i] + z[i]*z[i];
        }

        double tempo_static = omp_get_wtime() - inicio_static;

        // -------------------------------
        // schedule(dynamic, 1000)
        // -------------------------------
        double inicio_dynamic = omp_get_wtime();

        #pragma omp parallel for schedule(dynamic, 1000)
        for (int i = 0; i < N; i++) {
            a[i] = x[i]*x[i] + y[i]*y[i] + z[i]*z[i];
        }

        double tempo_dynamic = omp_get_wtime() - inicio_dynamic;

        // Resultados
        cout << "Tempo com schedule(static):  " << tempo_static  << " segundos" << endl;
        cout << "Tempo com schedule(dynamic): " << tempo_dynamic << " segundos" << endl;
    }

    delete[] x;
    delete[] y;
    delete[] z;
    delete[] a;

    return 0;
}

/*
2*/