#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#include "avaliacao.h"
#include "solucao.h"
#include "pesquisaLocal.h"

int main(int argc, char *argv[]) {

    if (argc < 2) return 1;

    srand(time(NULL));

    FILE *instancia = fopen(argv[1], "r");
    if (instancia == NULL) {
        printf("Erro ao abrir %s\n", argv[1]);
        return 1;
    }

    int nProjetos;
    fscanf(instancia, "%d", &nProjetos);
    int nParesIncompativeis;
    fscanf(instancia, "%d", &nParesIncompativeis);

    int *beneficios = malloc(nProjetos * sizeof(int));
    if (beneficios == NULL) {
        printf("Sem memoria\n");
        fclose(instancia);
        return 1;
    }

    int maxBeneficio = 0;
    for (int i = 0; i < nProjetos; i++) {
        fscanf(instancia, "%d", &beneficios[i]);
        if (beneficios[i] > maxBeneficio)
            maxBeneficio = beneficios[i];
    }
    int penalizacao = maxBeneficio + 1;

    int *incomp = calloc(nProjetos * nProjetos, sizeof(int));
    if (incomp == NULL) {
        printf("Sem memoria\n");
        free(beneficios);
        fclose(instancia);
        return 1;
    }

    for (int i = 0; i < nParesIncompativeis; i++) {
        int j, k;
        fscanf(instancia, "%d %d", &j, &k);
        incomp[(j-1) * nProjetos + (k-1)] = 1;
        incomp[(k-1) * nProjetos + (j-1)] = 1;
    }

    int runs = 10;
    if (argc >= 3) runs = atoi(argv[2]);

    int iteracoes = 10000;
    if (argc >= 4) iteracoes = atoi(argv[3]);

    int aceitaIgual = 1;
    if (argc >= 5) aceitaIgual = atoi(argv[4]);

    int vizinhanca = 1;
    if (argc >= 6) vizinhanca = atoi(argv[5]);

    int algoritmo = 1;
    if (argc >= 7) algoritmo = atoi(argv[6]);

    double tMax = 100;
    if (argc >= 8) tMax = atof(argv[7]);

    double tMin = 0.01;
    if (argc >= 9) tMin = atof(argv[8]);

    int melhorBeneficio = 0;
    int somaBeneficios = 0;
    double somaQuadrados = 0;
    int validas = 0;

    for (int r = 0; r < runs; r++) {
        int solucao[nProjetos];
        geraSolucaoInicial(solucao, nProjetos);

        if (algoritmo == 2)
            recristalizacao(solucao, beneficios, incomp, nProjetos, penalizacao, tMax, tMin, vizinhanca);
        else
            trepaColinas(solucao, beneficios, incomp, nProjetos, penalizacao, iteracoes, aceitaIgual, vizinhanca);

        if (contaConflitosSolucao(solucao, incomp, nProjetos) > 0)
            continue;

        validas++;

        int beneficio = calculaBeneficioSolucao(solucao, beneficios, nProjetos);
        somaBeneficios += beneficio;
        somaQuadrados += (double)beneficio * beneficio; /* variancia */
        if (beneficio > melhorBeneficio)
            melhorBeneficio = beneficio;
    }

    if (validas > 0) {
        double media = (double)somaBeneficios / validas;
        double desvio = sqrt(somaQuadrados / validas - media * media);
        printf("Melhor: %d\n", melhorBeneficio);
        printf("MBF: %.2f\n", media);
        printf("Desvio padrao: %.2f\n", desvio);
    } else {
        printf("Nenhuma solucao valida\n");
    }
    
    printf("Invalidas: %.1f%%\n", 100.0 * (runs - validas) / runs);

    free(incomp);
    free(beneficios);
    fclose(instancia);
    return 0;
}