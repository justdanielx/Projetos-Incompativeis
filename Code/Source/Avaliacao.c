#include "Avaliacao.h"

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

void reparaSolucao(int solucao[], int beneficios[], int incomp[], int nProjetos) {

    int conflitosProjeto[nProjetos];

    while (1) {
        int existeConflito = 0;
        for (int i = 0; i < nProjetos; i++)
            conflitosProjeto[i] = 0;

        for (int i = 0; i < nProjetos; i++) {
            if (solucao[i] == 0)
                continue;
            for (int j = i+1; j < nProjetos; j++) {
                if (incomp[i * nProjetos + j] == 1 && solucao[j] == 1) {
                    conflitosProjeto[i]++;
                    conflitosProjeto[j]++;
                    existeConflito = 1;
                }
            }
        }

        if (!existeConflito)
            return;

        int remover = -1;
        double piorRacio = 0;
        for (int i = 0; i < nProjetos; i++) {
            if (conflitosProjeto[i] == 0)
                continue;
            double racio = (double)beneficios[i] / conflitosProjeto[i];
            if (remover == -1 || racio < piorRacio) {
                remover = i;
                piorRacio = racio;
            }
        }
        solucao[remover] = 0;
    }
}

int avaliaSolucao(int solucao[], int beneficios[], int incomp[], int nProjetos, int penalizacao, int restricao) {

    if (restricao == REPARACAO)
        reparaSolucao(solucao, beneficios, incomp, nProjetos);

    return calculaQualidade(solucao, beneficios, incomp, nProjetos, penalizacao);
}
