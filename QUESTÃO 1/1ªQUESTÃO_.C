#include <stdio.h>
#include <string.h>

#define ESTADOS 26

typedef struct {
    char nome[30];
    int veiculos;
    int acidentes;
} Estado;

// (a) Procedimento para cadastrar os 26 estados
void cadastrarEstados(Estado v[]) {
    for (int i = 0; i < ESTADOS; i++) {
        printf("Estado %d:\n", i+1);
        printf("Nome: ");
        fflush(stdin);
        fgets(v[i].nome, 30, stdin);
        v[i].nome[strcspn(v[i].nome, "\n")] = 0;

        printf("Veiculos: ");
        scanf("%d", &v[i].veiculos);

        printf("Acidentes: ");
        scanf("%d", &v[i].acidentes);

        printf("\n");
    }
}

// (b) Maior e menor número de acidentes
void maiorMenorAcidentes(Estado v[], int *im, int *imenor) {
    *im = 0;
    *imenor = 0;

    for (int i = 1; i < ESTADOS; i++) {
        if (v[i].acidentes > v[*im].acidentes)
            *im = i;
        if (v[i].acidentes < v[*imenor].acidentes)
            *imenor = i;
    }
}

// (c) Percentual de veículos envolvidos em acidentes
float percentual(Estado v[], int i) {
    return (v[i].acidentes / (float)v[i].veiculos) * 100.0;
}

// (d) Média de acidentes
float mediaAcidentes(Estado v[]) {
    int soma = 0;
    for (int i = 0; i < ESTADOS; i++) soma += v[i].acidentes;
    return soma / (float)ESTADOS;
}

// (e) Estados acima da média
void acimaMedia(Estado v[], float media) {
    printf("\nEstados acima da média de acidentes:\n");
    for (int i = 0; i < ESTADOS; i++) {
        if (v[i].acidentes > media) {
            printf("%s — %d acidentes\n", v[i].nome, v[i].acidentes);
        }
    }
}

int main() {
    Estado estados[ESTADOS];
    int imax, imin;
    float media;

    cadastrarEstados(estados);

    maiorMenorAcidentes(estados, &imax, &imin);

    printf("\nMaior número de acidentes: %d (%s)\n",
           estados[imax].acidentes, estados[imax].nome);

    printf("Menor número de acidentes: %d (%s)\n",
           estados[imin].acidentes, estados[imin].nome);

    media = mediaAcidentes(estados);
    printf("\nMédia nacional de acidentes: %.2f\n", media);

    acimaMedia(estados, media);

    printf("\nPercentual de acidentes por estado:\n");
    for (int i = 0; i < ESTADOS; i++)
        printf("%s -> %.2f%%\n", estados[i].nome, percentual(estados, i));

    return 0;
}