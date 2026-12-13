#ifndef AVALIACAO_H
#define AVALIACAO_H

#define PENALIZACAO 1
#define REPARACAO 2

int calculaBeneficioSolucao(int solucao[], int beneficios[], int nProjetos);
int contaConflitosSolucao(int solucao[], int incomp[], int nProjetos);
int calculaQualidade(int solucao[], int beneficios[], int incomp[], int nProjetos, int penalizacao);
void reparaSolucao(int solucao[], int beneficios[], int incomp[], int nProjetos);
int avaliaSolucao(int solucao[], int beneficios[], int incomp[], int nProjetos, int penalizacao, int restricao);

#endif
