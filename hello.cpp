// Lista de Exercícios -  Programação Paralela (OpenMP)
/*Exercício 1 — “Hello World” Paralelo
a) Crie uma região paralela com #pragma omp parallel.
b) Cada thread deve imprimir uma mensagem indicando seu número (omp_get_thread_num()) e o total de threads (omp_get_num_threads()).
c) Configure o programa para rodar com 4 threads.*/

#include <iostream>
#include <omp.h>
using namespace std;

int main() {
    // Define o número de threads
    omp_set_num_threads(4);

    // Cria a região paralela
    #pragma omp parallel
    {
        int id = omp_get_thread_num();       // número da thread
        int total = omp_get_num_threads();   // total de threads

        cout << "Hello World " << id 
             << " de " << total << "!" << endl;
    }

    return 0;
}
