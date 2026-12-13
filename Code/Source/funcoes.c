#include <stdlib.h>

#include "funcoes.h"

int calculaBeneficioSolucao(int solucao[], int beneficios[], int nProjetos) {

    int total = 0;
    for (int i = 0; i < nProjetos; i++) {
        if (solucao[i] == 1)
            total += beneficios[i];
    }

    return total;
}

int contaConflitosSolucao(int solucao[], int incomp[], int nProjetos) {

    int conflitos = 0;
    for (int i = 0; i < nProjetos; i++) {
        for (int j = i+1; j < nProjetos; j++) {
            if (incomp[i * nProjetos + j] == 1 && solucao[i] == 1 && solucao[j] == 1)
                conflitos++;
        }
    }

    return conflitos;
}

int calculaQualidade(int solucao[], int beneficios[], int incomp[], int nProjetos, int penalizacao) {

    int beneficio = calculaBeneficioSolucao(solucao, beneficios, nProjetos);
    int conflitos = contaConflitosSolucao(solucao, incomp, nProjetos);

    return beneficio - (penalizacao*conflitos);
}



void geraSolucaoInicial(int solucao[], int nProjetos) {

    for (int i = 0; i < nProjetos; i++)
        solucao[i] = rand() % 2;

}



void geraVizinho1(int vizinho[], int solucao[], int nProjetos) {

    for (int i = 0; i < nProjetos; i++)
        vizinho[i] = solucao[i];

    int pos = rand() % nProjetos;
    if (vizinho[pos] == 0) vizinho[pos] = 1;
    else if (vizinho[pos] == 1) vizinho[pos] = 0;
}