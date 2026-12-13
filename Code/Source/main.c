#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#include "Avaliacao.h"
#include "Solucao.h"
#include "PesquisaLocal.h"
#include "Genetico.h"

int main(int argc, char *argv[]) {

    if (argc < 2) {
        printf("Uso: programa <instancia> [runs] [algoritmo] [restricao] [vizinhanca] [iteracoes] [aceitaIgual] [tMax] [tMin] [arrefecimento] [k] [populacao] [geracoes] [pr] [pm] [selecao] [tamTorneio] [recombinacao] [mutacao] [iteracoesHibrido] [seed] [csv] [etiqueta]\n");
        printf("Exemplo: programa Instancias/projets_150.txt 10 4 2\n");
        return 1;
    }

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

    int algoritmo = 1;
    if (argc >= 4) algoritmo = atoi(argv[3]);

    int restricao = 1;
    if (argc >= 5) restricao = atoi(argv[4]);

    int vizinhanca = 1;
    if (argc >= 6) vizinhanca = atoi(argv[5]);

    int iteracoes = 10000;
    if (argc >= 7) iteracoes = atoi(argv[6]);

    int aceitaIgual = 1;
    if (argc >= 8) aceitaIgual = atoi(argv[7]);

    double tMax = 100;
    if (argc >= 9) tMax = atof(argv[8]);

    double tMin = 0.01;
    if (argc >= 10) tMin = atof(argv[9]);

    double arrefecimento = 0.99;
    if (argc >= 11) arrefecimento = atof(argv[10]);

    int iteracoesTemperatura = 5;
    if (argc >= 12) iteracoesTemperatura = atoi(argv[11]);

    int tamPopulacao = 100;
    if (argc >= 13) tamPopulacao = atoi(argv[12]);

    int geracoes = 500;
    if (argc >= 14) geracoes = atoi(argv[13]);

    double probRecombinacao = 0.7;
    if (argc >= 15) probRecombinacao = atof(argv[14]);

    double probMutacao = 0.001;
    if (argc >= 16) probMutacao = atof(argv[15]);

    int selecao = 1;
    if (argc >= 17) selecao = atoi(argv[16]);

    int tamTorneio = 2;
    if (argc >= 18) tamTorneio = atoi(argv[17]);

    int recombinacao = 1;
    if (argc >= 19) recombinacao = atoi(argv[18]);

    int mutacao = 1;
    if (argc >= 20) mutacao = atoi(argv[19]);

    int iteracoesHibrido = 1000;
    if (argc >= 21) iteracoesHibrido = atoi(argv[20]);

    int seed = (int)time(NULL);
    if (argc >= 22) seed = atoi(argv[21]);

    srand(seed);

    char *nomeCsv = NULL;
    if (argc >= 23) nomeCsv = argv[22];

    char *etiqueta = "sem_nome";
    if (argc >= 24) etiqueta = argv[23];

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

        if (algoritmo >= 3) {
            int hibrido = 0;
            if (algoritmo == 4) hibrido = 1;
            if (algoritmo == 5) hibrido = 2;
            beneficio = algoritmoGenetico(solucao, beneficios, incomp, nProjetos, penalizacao, tamPopulacao, geracoes, probRecombinacao, probMutacao, selecao, tamTorneio, recombinacao, mutacao, restricao, hibrido, iteracoesHibrido, &percInvalidos);
        } else {
            geraSolucaoInicial(solucao, nProjetos);
            if (algoritmo == 2)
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
