#ifndef PESQUISA_LOCAL_H
#define PESQUISA_LOCAL_H

void geraVizinho1(int vizinho[], int solucao[], int nProjetos);
void geraVizinho2(int vizinho[], int solucao[], int incomp[], int nProjetos);
int trepaColinas(int solucao[], int beneficios[], int incomp[], int nProjetos, int penalizacao, int iteracoes, int aceitaIgual, int vizinhanca);
int recristalizacao(int solucao[], int beneficios[], int incomp[], int nProjetos, int penalizacao, double tMax, double tMin, int vizinhanca);

#endif
