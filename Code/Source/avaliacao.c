#include "avaliacao.h"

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
