#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#include "Avaliacao.h"
#include "Solucao.h"
#include "PesquisaLocal.h"
#include "Genetico.h"

int leInteiro(int argc, char *argv[], char *chave, int valorPorDefeito) {

    int tam = strlen(chave);
    for (int i = 4; i < argc; i++)
        if (strncmp(argv[i], chave, tam) == 0 && argv[i][tam] == '=')
            return atoi(argv[i] + tam + 1);
    return valorPorDefeito;
}

double leReal(int argc, char *argv[], char *chave, double valorPorDefeito) {

    int tam = strlen(chave);
    for (int i = 4; i < argc; i++)
        if (strncmp(argv[i], chave, tam) == 0 && argv[i][tam] == '=')
            return atof(argv[i] + tam + 1);
    return valorPorDefeito;
}

char *leTexto(int argc, char *argv[], char *chave) {

    int tam = strlen(chave);
    for (int i = 4; i < argc; i++)
        if (strncmp(argv[i], chave, tam) == 0 && argv[i][tam] == '=')
            return argv[i] + tam + 1;
    return NULL;
}

int main(int argc, char *argv[]) {

    if (argc < 2) return 1;

    srand(leInteiro(argc, argv, "seed", (int)time(NULL)));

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

    char *algoritmo = "tc";
    if (argc >= 4) algoritmo = argv[3];

    int iteracoes = leInteiro(argc, argv, "it", 10000);
    int aceitaIgual = leInteiro(argc, argv, "igual", 1);
    int vizinhanca = leInteiro(argc, argv, "viz", 1);
    int restricao = leInteiro(argc, argv, "rest", PENALIZACAO);
    double tMax = leReal(argc, argv, "tmax", 100);
    double tMin = leReal(argc, argv, "tmin", 0.01);
    double arrefecimento = leReal(argc, argv, "arref", 0.99);
    int iteracoesTemperatura = leInteiro(argc, argv, "k", 5);

    ParametrosAG param;
    param.tamPopulacao = leInteiro(argc, argv, "pop", 100);
    param.geracoes = leInteiro(argc, argv, "ger", 500);
    param.probRecombinacao = leReal(argc, argv, "pr", 0.7);
    param.probMutacao = leReal(argc, argv, "pm", 0.001);
    param.selecao = leInteiro(argc, argv, "sel", 1);
    param.tamTorneio = leInteiro(argc, argv, "tsize", 2);
    param.recombinacao = leInteiro(argc, argv, "rec", 1);
    param.mutacao = leInteiro(argc, argv, "mut", 1);
    param.restricao = restricao;
    param.hibrido = SEM_HIBRIDO;
    param.iteracoesHibrido = leInteiro(argc, argv, "ith", 1000);
    if (strcmp(algoritmo, "h1") == 0) param.hibrido = HIBRIDO_POPULACAO_INICIAL;
    if (strcmp(algoritmo, "h2") == 0) param.hibrido = HIBRIDO_POPULACAO_FINAL;

    char *nomeCsv = leTexto(argc, argv, "csv");
    char *etiqueta = leTexto(argc, argv, "id");
    if (etiqueta == NULL) etiqueta = algoritmo;
    FILE *csv = NULL;
    if (nomeCsv != NULL) {
        csv = fopen(nomeCsv, "a");
        if (csv == NULL) {
            printf("Erro ao abrir %s\n", nomeCsv);
            free(incomp);
            free(beneficios);
            fclose(instancia);
            return 1;
        }
    }

    int melhorBeneficio = 0;
    int somaBeneficios = 0;
    double somaQuadrados = 0;
    double somaInvalidos = 0;
    int validas = 0;
    int melhorSolucaoGlobal[nProjetos];

    for (int r = 0; r < runs; r++) {
        int solucao[nProjetos];
        int beneficio = -1;
        double percInvalidos = 0;

        if (strcmp(algoritmo, "ag") == 0 || strcmp(algoritmo, "h1") == 0 || strcmp(algoritmo, "h2") == 0) {
            beneficio = algoritmoGenetico(solucao, beneficios, incomp, nProjetos, penalizacao, param, &percInvalidos);
        } else {
            geraSolucaoInicial(solucao, nProjetos);
            if (strcmp(algoritmo, "rs") == 0)
                recristalizacao(solucao, beneficios, incomp, nProjetos, penalizacao, tMax, tMin, arrefecimento, iteracoesTemperatura, vizinhanca, restricao);
            else
                trepaColinas(solucao, beneficios, incomp, nProjetos, penalizacao, iteracoes, aceitaIgual, vizinhanca, restricao);

            if (contaConflitosSolucao(solucao, incomp, nProjetos) == 0)
                beneficio = calculaBeneficioSolucao(solucao, beneficios, nProjetos);
            else
                percInvalidos = 100;
        }

        somaInvalidos += percInvalidos;

        int valida = 0;
        int beneficioValido = 0;
        if (beneficio >= 0) {
            valida = 1;
            beneficioValido = beneficio;
        }

        if (csv != NULL)
            fprintf(csv, "%s;%s;%d;%d;%d;%.2f\n", argv[1], etiqueta, r + 1, beneficioValido, valida, percInvalidos);

        if (beneficio < 0)
            continue;

        validas++;
        somaBeneficios += beneficio;
        somaQuadrados += (double)beneficio * beneficio;
        if (beneficio > melhorBeneficio) {
            melhorBeneficio = beneficio;
            copiaSolucao(melhorSolucaoGlobal, solucao, nProjetos);
        }
    }

    if (validas > 0) {
        double media = (double)somaBeneficios / validas;
        double desvio = sqrt(somaQuadrados / validas - media * media);
        printf("Melhor: %d\n", melhorBeneficio);
        printf("MBF: %.2f\n", media);
        printf("Desvio padrao: %.2f\n", desvio);
        printf("Projetos escolhidos:");
        for (int i = 0; i < nProjetos; i++)
            if (melhorSolucaoGlobal[i] == 1)
                printf(" %d", i + 1);
        printf("\n");
    } else {
        printf("Nenhuma solucao valida\n");
    }
    printf("Invalidas: %.1f%%\n", somaInvalidos / runs);

    if (csv != NULL)
        fclose(csv);
    free(incomp);
    free(beneficios);
    fclose(instancia);
    return 0;
}
