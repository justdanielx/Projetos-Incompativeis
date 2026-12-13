#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "funcoes.h"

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

    free(incomp);
    free(beneficios);
    fclose(instancia);
    return 0;
}