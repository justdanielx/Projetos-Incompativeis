#include <stdlib.h>
#include <math.h>

#include "pesquisaLocal.h"
#include "avaliacao.h"
#include "solucao.h"

void geraVizinho1(int vizinho[], int solucao[], int nProjetos) {

    for (int i = 0; i < nProjetos; i++)
        vizinho[i] = solucao[i];

    int pos = rand() % nProjetos;
    if (vizinho[pos] == 0) vizinho[pos] = 1;
    else if (vizinho[pos] == 1) vizinho[pos] = 0;
}

void geraVizinho2(int vizinho[], int solucao[], int incomp[], int nProjetos) {

    for (int i = 0; i < nProjetos; i++)
        vizinho[i] = solucao[i];

    int pos = rand() % nProjetos;
    if (vizinho[pos] == 1) {
        vizinho[pos] = 0;
        return;
    }

    vizinho[pos] = 1;
    for (int j = 0; j < nProjetos; j++)
        if (incomp[pos * nProjetos + j] == 1)
            vizinho[j] = 0;
}

static void geraVizinho(int vizinho[], int solucao[], int incomp[], int nProjetos, int vizinhanca) {

    if (vizinhanca == 2)
        geraVizinho2(vizinho, solucao, incomp, nProjetos);
    else
        geraVizinho1(vizinho, solucao, nProjetos);
}

int trepaColinas(int solucao[], int beneficios[], int incomp[], int nProjetos, int penalizacao, int iteracoes, int aceitaIgual, int vizinhanca, int restricao) {
    
    int qualidadeAtual = avaliaSolucao(solucao, beneficios, incomp, nProjetos, penalizacao, restricao);
    int melhorQualidade = qualidadeAtual;

    for (int i = 0; i < iteracoes; i++) {
        int vizinho[nProjetos];
        geraVizinho(vizinho, solucao, incomp, nProjetos, vizinhanca);

        int qualidadeVizinho = avaliaSolucao(vizinho, beneficios, incomp, nProjetos, penalizacao, restricao);

        int aceita = 0;
        if (qualidadeVizinho > qualidadeAtual)
            aceita = 1;
        else if (aceitaIgual && qualidadeVizinho == qualidadeAtual)
            aceita = 1;

        if (aceita) {
            for (int j = 0; j < nProjetos; j++)
                solucao[j] = vizinho[j];
            qualidadeAtual = qualidadeVizinho;
        }

        if (melhorQualidade < qualidadeAtual)
            melhorQualidade = qualidadeAtual;
    }

    return melhorQualidade;
}

int recristalizacao(int solucao[], int beneficios[], int incomp[], int nProjetos, int penalizacao, double tMax, double tMin, double arrefecimento, int iteracoesTemperatura, int vizinhanca, int restricao) {

    int qualidadeAtual = avaliaSolucao(solucao, beneficios, incomp, nProjetos, penalizacao, restricao);
    int melhorQualidade = qualidadeAtual;
    int melhorSolucao[nProjetos];
    copiaSolucao(melhorSolucao, solucao, nProjetos);

    double t = tMax;
    while (t > tMin) {
        for (int k = 0; k < iteracoesTemperatura; k++) {
            int vizinho[nProjetos];
            geraVizinho(vizinho, solucao, incomp, nProjetos, vizinhanca);

            int qualidadeVizinho = avaliaSolucao(vizinho, beneficios, incomp, nProjetos, penalizacao, restricao);

            int aceita = 0;
            if (qualidadeVizinho >= qualidadeAtual)
                aceita = 1;
            else if (aleatorio01() < exp((qualidadeVizinho - qualidadeAtual) / t))
                aceita = 1;

            if (aceita) {
                copiaSolucao(solucao, vizinho, nProjetos);
                qualidadeAtual = qualidadeVizinho;
            }

            if (qualidadeAtual > melhorQualidade) {
                melhorQualidade = qualidadeAtual;
                copiaSolucao(melhorSolucao, solucao, nProjetos);
            }
        }
        t = t * arrefecimento;
    }

    copiaSolucao(solucao, melhorSolucao, nProjetos);
    return melhorQualidade;
}
