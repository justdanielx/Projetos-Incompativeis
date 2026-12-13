#ifndef GENETICO_H
#define GENETICO_H

#define SEM_HIBRIDO 0
#define HIBRIDO_POPULACAO_INICIAL 1
#define HIBRIDO_POPULACAO_FINAL 2

typedef struct {
    int tamPopulacao;
    int geracoes;
    double probRecombinacao;
    double probMutacao;
    int selecao;
    int tamTorneio;
    int recombinacao;
    int mutacao;
    int restricao;
    int hibrido;
    int iteracoesHibrido;
} ParametrosAG;

int algoritmoGenetico(int melhorSolucao[], int beneficios[], int incomp[], int nProjetos, int penalizacao, ParametrosAG param, double *percInvalidosFinal);

#endif
