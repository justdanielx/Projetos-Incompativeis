#include <stdlib.h>

#include "Solucao.h"

void geraSolucaoInicial(int solucao[], int nProjetos) {

    for (int i = 0; i < nProjetos; i++)
        solucao[i] = rand() % 2;

}

void copiaSolucao(int destino[], int origem[], int nProjetos) {

    for (int i = 0; i < nProjetos; i++)
        destino[i] = origem[i];
}

double aleatorio01(void) {

    return rand() / ((double)RAND_MAX + 1.0);
}
