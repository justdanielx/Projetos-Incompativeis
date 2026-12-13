#include <stdio.h>
#include <stdlib.h>

#include "Genetico.h"
#include "Avaliacao.h"
#include "Solucao.h"
#include "PesquisaLocal.h"

int torneio(int qualidade[], int tamPopulacao, int tamTorneio) {

    int melhor = rand() % tamPopulacao;
    for (int i = 1; i < tamTorneio; i++) {
        int candidato = rand() % tamPopulacao;
        if (qualidade[candidato] > qualidade[melhor])
            melhor = candidato;
    }
    return melhor;
}

int roleta(int qualidade[], int tamPopulacao) {

    int minimo = qualidade[0];
    for (int i = 1; i < tamPopulacao; i++)
        if (qualidade[i] < minimo)
            minimo = qualidade[i];

    double total = 0;
    for (int i = 0; i < tamPopulacao; i++)
        total += qualidade[i] - minimo + 1;

    double alvo = aleatorio01() * total;
    double acumulado = 0;
    for (int i = 0; i < tamPopulacao; i++) {
        acumulado += qualidade[i] - minimo + 1;
        if (acumulado > alvo)
            return i;
    }
    return tamPopulacao - 1;
}

void recombinacaoUmPonto(int pai[], int mae[], int filho1[], int filho2[], int nProjetos) {

    int corte = 1 + rand() % (nProjetos - 1);
    for (int i = 0; i < nProjetos; i++) {
        if (i < corte) {
            filho1[i] = pai[i];
            filho2[i] = mae[i];
        } else {
            filho1[i] = mae[i];
            filho2[i] = pai[i];
        }
    }
}

void recombinacaoUniforme(int pai[], int mae[], int filho1[], int filho2[], int nProjetos) {

    for (int i = 0; i < nProjetos; i++) {
        if (rand() % 2 == 0) {
            filho1[i] = pai[i];
            filho2[i] = mae[i];
        } else {
            filho1[i] = mae[i];
            filho2[i] = pai[i];
        }
    }
}

void mutacaoBinaria(int individuo[], int nProjetos, double probMutacao) {

    for (int i = 0; i < nProjetos; i++)
        if (aleatorio01() < probMutacao)
            individuo[i] = 1 - individuo[i];
}

void mutacaoTroca(int individuo[], int nProjetos, double probMutacao) {

    int uns = 0;
    for (int i = 0; i < nProjetos; i++)
        uns += individuo[i];
    if (uns == 0 || uns == nProjetos)
        return;

    for (int i = 0; i < nProjetos; i++) {
        if (aleatorio01() < probMutacao) {
            int j;
            do {
                j = rand() % nProjetos;
            } while (individuo[j] == individuo[i]);
            int aux = individuo[i];
            individuo[i] = individuo[j];
            individuo[j] = aux;
        }
    }
}

void atualizaMelhor(int individuo[], int beneficios[], int incomp[], int nProjetos, int melhorSolucao[], int *melhorBeneficio) {

    if (contaConflitosSolucao(individuo, incomp, nProjetos) > 0)
        return;

    int beneficio = calculaBeneficioSolucao(individuo, beneficios, nProjetos);
    if (beneficio > *melhorBeneficio) {
        *melhorBeneficio = beneficio;
        copiaSolucao(melhorSolucao, individuo, nProjetos);
    }
}

int algoritmoGenetico(int melhorSolucao[], int beneficios[], int incomp[], int nProjetos, int penalizacao, int tamPopulacao, int geracoes, double probRecombinacao, double probMutacao, int selecao, int tamTorneio, int recombinacao, int mutacao, int restricao, int hibrido, int iteracoesHibrido, double *percInvalidosFinal) {

    int tam = tamPopulacao;
    int *populacao = malloc(sizeof(int) * tam * nProjetos);
    int *descendentes = malloc(sizeof(int) * tam * nProjetos);
    int *qualidade = malloc(sizeof(int) * tam);
    if (populacao == NULL || descendentes == NULL || qualidade == NULL) {
        printf("Sem memoria\n");
        exit(1);
    }

    int melhorBeneficio = -1;

    for (int p = 0; p < tam; p++) {
        int *individuo = populacao + p * nProjetos;
        geraSolucaoInicial(individuo, nProjetos);
        if (hibrido == 1)
            qualidade[p] = trepaColinas(individuo, beneficios, incomp, nProjetos, penalizacao, iteracoesHibrido, 1, 2, restricao);
        else
            qualidade[p] = avaliaSolucao(individuo, beneficios, incomp, nProjetos, penalizacao, restricao);
        atualizaMelhor(individuo, beneficios, incomp, nProjetos, melhorSolucao, &melhorBeneficio);
    }

    for (int g = 0; g < geracoes; g++) {
        for (int p = 0; p < tam; p += 2) {
            int iPai, iMae;
            if (selecao == 2) {
                iPai = roleta(qualidade, tam);
                iMae = roleta(qualidade, tam);
            } else {
                iPai = torneio(qualidade, tam, tamTorneio);
                iMae = torneio(qualidade, tam, tamTorneio);
            }
            int *pai = populacao + iPai * nProjetos;
            int *mae = populacao + iMae * nProjetos;

            int extra[nProjetos];
            int *filho1 = descendentes + p * nProjetos;
            int *filho2 = extra;
            if (p + 1 < tam)
                filho2 = descendentes + (p + 1) * nProjetos;

            if (aleatorio01() < probRecombinacao) {
                if (recombinacao == 2)
                    recombinacaoUniforme(pai, mae, filho1, filho2, nProjetos);
                else
                    recombinacaoUmPonto(pai, mae, filho1, filho2, nProjetos);
            } else {
                copiaSolucao(filho1, pai, nProjetos);
                copiaSolucao(filho2, mae, nProjetos);
            }
        }

        for (int p = 0; p < tam; p++) {
            int *individuo = descendentes + p * nProjetos;
            if (mutacao == 2)
                mutacaoTroca(individuo, nProjetos, probMutacao);
            else
                mutacaoBinaria(individuo, nProjetos, probMutacao);
            qualidade[p] = avaliaSolucao(individuo, beneficios, incomp, nProjetos, penalizacao, restricao);
            atualizaMelhor(individuo, beneficios, incomp, nProjetos, melhorSolucao, &melhorBeneficio);
        }

        int *aux = populacao;
        populacao = descendentes;
        descendentes = aux;
    }

    int invalidos = 0;
    for (int p = 0; p < tam; p++)
        if (contaConflitosSolucao(populacao + p * nProjetos, incomp, nProjetos) > 0)
            invalidos++;
    *percInvalidosFinal = 100.0 * invalidos / tam;

    if (hibrido == 2) {
        for (int p = 0; p < tam; p++) {
            int *individuo = populacao + p * nProjetos;
            trepaColinas(individuo, beneficios, incomp, nProjetos, penalizacao, iteracoesHibrido, 1, 2, restricao);
            atualizaMelhor(individuo, beneficios, incomp, nProjetos, melhorSolucao, &melhorBeneficio);
        }
    }

    free(populacao);
    free(descendentes);
    free(qualidade);
    return melhorBeneficio;
}
