#include <stdio.h>

int main(int argc, char *argv[]) {

    if (argc < 2) return 1;

    FILE *instancia = fopen(argv[1], "r");
    if (instancia == NULL) {
        printf("Erro ao abrir %s\n", argv[1]);
        return 1;
    }

    int nProjetos;
    fscanf(instancia, "%d", &nProjetos);
    int nParesIncompativeis;
    fscanf(instancia, "%d", &nParesIncompativeis);


    fclose(instancia);
    return 0;
}