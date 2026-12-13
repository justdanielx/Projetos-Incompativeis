#include <stdlib.h>
#include <math.h>

#include "pesquisaLocal.h"
#include "avaliacao.h"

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
    if (vizinho[pos] == 1) vizinho[pos] = 0;
    else if (vizinho[pos] == 0) {
        vizinho[pos] = 1;
        for (int i = 0; i < nProjetos; i++) {
            if (incomp[pos * nProjetos + i] == 1)
                vizinho[i] = 0;
        }
    }
}

int trepaColinas(int solucao[], int beneficios[], int incomp[], int nProjetos, int penalizacao, int iteracoes, int aceitaIgual, int vizinhanca) {
    
    int qualidadeAtual = calculaQualidade(solucao, beneficios, incomp, nProjetos, penalizacao);
    int melhorQualidade = qualidadeAtual;

    for (int i = 0; i < iteracoes; i++) {
        int vizinho[nProjetos];
        if (vizinhanca == 1)
            geraVizinho1(vizinho, solucao, nProjetos);
        else
            geraVizinho2(vizinho, solucao, incomp, nProjetos);

        int qualidadeVizinho = calculaQualidade(vizinho, beneficios, incomp, nProjetos, penalizacao);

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

int recristalizacao(int solucao[], int beneficios[], int incomp[], int nProjetos, int penalizacao, double tMax, double tMin, int vizinhanca) {

    int qualidadeAtual = calculaQualidade(solucao, beneficios, incomp, nProjetos, penalizacao);
    int melhorQualidade = qualidadeAtual;
    int melhor[nProjetos];
    for (int j = 0; j < nProjetos; j++)
        melhor[j] = solucao[j];

    double t = tMax;

    while (t > tMin) {
        for (int i = 0; i < 5; i++) {
            int vizinho[nProjetos];
            if (vizinhanca == 2)
                geraVizinho2(vizinho, solucao, incomp, nProjetos);
            else
                geraVizinho1(vizinho, solucao, nProjetos);

            int qualidadeVizinho = calculaQualidade(vizinho, beneficios, incomp, nProjetos, penalizacao);

            int aceita = 0;
            if (qualidadeVizinho >= qualidadeAtual)
                aceita = 1;
            else if (rand() / (double)RAND_MAX <= exp((qualidadeVizinho - qualidadeAtual) / t))
                aceita = 1;

            if (aceita) {
                for (int j = 0; j < nProjetos; j++)
                    solucao[j] = vizinho[j];
                qualidadeAtual = qualidadeVizinho;
            }

            if (qualidadeAtual > melhorQualidade) {
                melhorQualidade = qualidadeAtual;
                for (int j = 0; j < nProjetos; j++)
                    melhor[j] = solucao[j];
            }
        }

        t = t * 0.99;
    }

    for (int j = 0; j < nProjetos; j++)
        solucao[j] = melhor[j];

    return melhorQualidade;
}
