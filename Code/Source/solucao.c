#include <stdlib.h>

#include "solucao.h"

void geraSolucaoInicial(int solucao[], int nProjetos) {

    for (int i = 0; i < nProjetos; i++)
        solucao[i] = rand() % 2;

}
