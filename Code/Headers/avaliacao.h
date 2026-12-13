#ifndef AVALIACAO_H
#define AVALIACAO_H

int calculaBeneficioSolucao(int solucao[], int beneficios[], int nProjetos);
int contaConflitosSolucao(int solucao[], int incomp[], int nProjetos);
int calculaQualidade(int solucao[], int beneficios[], int incomp[], int nProjetos, int penalizacao);

#endif
