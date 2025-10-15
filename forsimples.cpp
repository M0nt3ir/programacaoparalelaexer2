/*Exercício 2 — Paralelizando um for simples
a) Crie um vetor v de tamanho 100 e inicialize todos os elementos com o valor 1.
b) Escreva um loop sequencial que soma todos os elementos.
c) Refaça o loop com #pragma omp parallel for reduction(+:soma).
d) Compare os resultados e explique por que a diretiva reduction é necessária.*/

#include <iostream>
#include <omp.h>
using namespace std;

int main() {
    const int N = 100;
    int v[N];
    int soma_seq = 0;
    int soma_paralelo = 0;

    // a) Inicializa o vetor com 1
    for (int i = 0; i < N; i++) {
        v[i] = 1;
    }

    // b) Soma sequencial
    for (int i = 0; i < N; i++) {
        soma_seq += v[i];
    }

    // c) Soma paralela com reduction
    #pragma omp parallel for reduction(+:soma_paralelo) num_threads(4)
    for (int i = 0; i < N; i++) {
        soma_paralelo += v[i];
    }

    // Mostra os resultados
    cout << "Soma sequencial = " << soma_seq << endl;
    cout << "Soma paralela   = " << soma_paralelo << endl;

    return 0;
}

/*Sem a diretiva reduction, todas as threads modificariam a mesma variável soma ao mesmo tempo,
o que causa uma condição de corrida.
A cláusula reduction(+:soma) faz com que:
1. Cada thread tenha sua própria cópia privada de soma
2. Cada thread acumule sua parte da soma localmente
3. Ao final do loop, o OpenMP combina todas as somas parciais na variável globaal
*/