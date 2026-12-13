#ifndef FUNCOES_H
#define FUNCOES_H

int calculaBeneficioSolucao(int solucao[], int beneficios[], int nProjetos);
int contaConflitosSolucao(int solucao[], int incomp[], int nProjetos);
int calculaQualidade(int solucao[], int beneficios[], int incomp[], int nProjetos, int penalizacao);
void geraSolucaoInicial(int solucao[], int nProjetos);
void geraVizinho1(int vizinho[], int solucao[], int nProjetos);

#endif