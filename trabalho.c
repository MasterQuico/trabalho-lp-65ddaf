/**
 * @file main.c
 * @brief Programa de manipulacao de vetores e matrizes (Projeto 65DDAF).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define TAM 10
#define MIN_VAL -7
#define MAX_VAL 28

void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void mostrar_ajuda(void) {
    printf("\n==================== PAGINA DE AJUDA ====================\n");
    printf("Este programa le %d inteiros entre %d e %d e permite:\n", TAM, MIN_VAL, MAX_VAL);
    printf("  1  - Identificar o maximo do vetor\n");
    printf("  2  - Matriz 10x10 (1a linha original + permutacoes)\n");
    printf("  3  - Somar a 1a metade do vetor com a 2a metade\n");
    printf("  4  - Calcular a tangente (radianos) da 1a metade\n");
    printf("  5  - Devolver valores maiores que 2 e divisiveis por 5\n");
    printf("  6  - Ordenar o vetor por ordem crescente (exceto 1o e ultimo)\n");
    printf("  7  - Mostrar esta pagina de ajuda\n");
    printf("  8  - [Extra] Ler novo vetor e somar 1o vetor + 2 * 2o vetor\n");
    printf("  9  - [Extra] Identificar numeros primos no vetor inicial\n");
    printf("  10 - [Extra] Vetor aleatorio 1x10 e matriz produto 10x10\n");
    printf("  11 - [Extra] Calcular e mostrar a matriz transposta\n");
    printf("  0  - Sair do programa\n");
    printf("=========================================================\n");
}

void ler_vetor(int vetor[TAM]) {
    int valor;
    for (int i = 0; i < TAM; i++) {
        while (1) {
            printf("Elemento [%d/%d] (entre %d e %d): ", i + 1, TAM, MIN_VAL, MAX_VAL);
            if (scanf("%d", &valor) != 1) {
                printf("Entrada invalida! Introduza apenas numeros inteiros.\n");
                limpar_buffer();
            } else if (valor < MIN_VAL || valor > MAX_VAL) {
                printf("Valor fora do intervalo [%d, %d]. Tente novamente.\n", MIN_VAL, MAX_VAL);
                limpar_buffer();
            } else {
                vetor[i] = valor;
                limpar_buffer();
                break;
            }
        }
    }
}

void imprimir_vetor(const int vetor[], int tamanho) {
    printf("[ ");
    for (int i = 0; i < tamanho; i++) {
        printf("%d ", vetor[i]);
    }
    printf("]\n");
}

void imprimir_matriz(const int matriz[TAM][TAM]) {
    for (int i = 0; i < TAM; i++) {
        imprimir_vetor(matriz[i], TAM);
    }
}

int calcular_maximo(const int vetor[TAM]) {
    int max = vetor[0];
    for (int i = 1; i < TAM; i++) {
        if (vetor[i] > max) {
            max = vetor[i];
        }
    }
    return max;
}

void gerar_matriz_permutacoes(const int vetor[TAM], int matriz[TAM][TAM]) {
    for (int j = 0; j < TAM; j++) {
        matriz[0][j] = vetor[j];
    }

    for (int i = 1; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            matriz[i][j] = vetor[j];
        }
        for (int j = 0; j < TAM; j++) {
            int k = rand() % TAM;
            int aux = matriz[i][j];
            matriz[i][j] = matriz[i][k];
            matriz[i][k] = aux;
        }
    }
}

void somar_metades(const int vetor[TAM], int resultado[TAM / 2]) {
    int metade = TAM / 2;
    for (int i = 0; i < metade; i++) {
        resultado[i] = vetor[i] + vetor[i + metade];
    }
}

void calcular_tangente_metade(const int vetor[TAM]) {
    int metade = TAM / 2;
    printf("Tangente da 1a metade (radianos): [ ");
    for (int i = 0; i < metade; i++) {
        printf("%.3f ", tan((double)vetor[i]));
    }
    printf("]\n");
}

void mostrar_maiores2_div5(const int vetor[TAM]) {
    int encontrou = 0;
    printf("Valores maiores que 2 e divisiveis por 5: ");
    for (int i = 0; i < TAM; i++) {
        if (vetor[i] > 2 && vetor[i] % 5 == 0) {
            printf("%d ", vetor[i]);
            encontrou = 1;
        }
    }
    if (!encontrou) {
        printf("Nenhum valor encontrado.");
    }
    printf("\n");
}

void ordenar_exceto_extremos(const int vetor[TAM], int resultado[TAM]) {
    for (int i = 0; i < TAM; i++) {
        resultado[i] = vetor[i];
    }

    for (int i = 1; i < TAM - 2; i++) {
        for (int j = i + 1; j < TAM - 1; j++) {
            if (resultado[i] > resultado[j]) {
                int aux = resultado[i];
                resultado[i] = resultado[j];
                resultado[j] = aux;
            }
        }
    }
}

void somar_com_dobro(const int v1[TAM], const int v2[TAM], int resultado[TAM]) {
    for (int i = 0; i < TAM; i++) {
        resultado[i] = v1[i] + 2 * v2[i];
    }
}

int eh_primo(int n) {
    if (n <= 1) {
        return 0;
    }
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

void mostrar_primos(const int vetor[TAM]) {
    int encontrou = 0;
    printf("Numeros primos no vetor inicial: ");
    for (int i = 0; i < TAM; i++) {
        if (eh_primo(vetor[i])) {
            printf("%d ", vetor[i]);
            encontrou = 1;
        }
    }
    if (!encontrou) {
        printf("Nenhum primo encontrado.");
    }
    printf("\n");
}

void gerar_produto_vetores(const int vetor[TAM], int matriz[TAM][TAM]) {
    int aleatorio[TAM];

    for (int i = 0; i < TAM; i++) {
        aleatorio[i] = (rand() % (MAX_VAL - MIN_VAL + 1)) + MIN_VAL;
    }

    printf("Vetor 1x10 aleatorio gerado:\n");
    imprimir_vetor(aleatorio, TAM);

    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            matriz[i][j] = vetor[i] * aleatorio[j];
        }
    }

    printf("Matriz produto 10x10:\n");
    imprimir_matriz(matriz);
}

void calcular_transposta(const int matriz[TAM][TAM], int transposta[TAM][TAM]) {
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            transposta[j][i] = matriz[i][j];
        }
    }

    printf("Matriz transposta 10x10:\n");
    imprimir_matriz(transposta);
}

int main(int argc, char *argv[]) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0) {
            mostrar_ajuda();
            return 0;
        }
    }

    srand((unsigned int)time(NULL));

    int vetor[TAM], vetor2[TAM], resultado[TAM], metade[TAM / 2];
    int matriz_perm[TAM][TAM], matriz_prod[TAM][TAM], transposta[TAM][TAM];
    int opcao, produto_gerado = 0;

    printf("=== Leitura do vetor inicial (%d valores) ===\n", TAM);
    ler_vetor(vetor);

    do {
        printf("\n--- MENU ---\n");
        printf("1.  Identificar o maximo do vetor\n");
        printf("2.  Matriz 10x10 com permutacoes\n");
        printf("3.  Soma da 1a metade com a 2a metade\n");
        printf("4.  Tangente da 1a metade\n");
        printf("5.  Valores maiores que 2 e divisiveis por 5\n");
        printf("6.  Ordenar vetor (exceto 1o e ultimo)\n");
        printf("7.  Ajuda\n");
        printf("8.  Somar vetor inicial com o dobro de um novo vetor\n");
        printf("9.  Identificar numeros primos no vetor inicial\n");
        printf("10. Gerar vetor 1x10 aleatorio e matriz produto 10x10\n");
        printf("11. Calcular e mostrar matriz transposta\n");
        printf("0.  Sair\n");
        printf("Opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Opcao invalida!\n");
            limpar_buffer();
            opcao = -1;
            continue;
        }
        limpar_buffer();

        switch (opcao) {
            case 1:
                printf("Maximo do vetor: %d\n", calcular_maximo(vetor));
                break;

            case 2:
                gerar_matriz_permutacoes(vetor, matriz_perm);
                printf("Matriz 10x10 (1a linha original + permutacoes):\n");
                imprimir_matriz(matriz_perm);
                break;

            case 3:
                somar_metades(vetor, metade);
                printf("Soma das metades: ");
                imprimir_vetor(metade, TAM / 2);
                break;

            case 4:
                calcular_tangente_metade(vetor);
                break;

            case 5:
                mostrar_maiores2_div5(vetor);
                break;

            case 6:
                ordenar_exceto_extremos(vetor, resultado);
                printf("Vetor ordenado (exceto extremos): ");
                imprimir_vetor(resultado, TAM);
                break;

            case 7:
                mostrar_ajuda();
                break;

            case 8:
                printf("=== Leitura do 2o vetor ===\n");
                ler_vetor(vetor2);
                somar_com_dobro(vetor, vetor2, resultado);
                printf("Resultado (v1 + 2 * v2): ");
                imprimir_vetor(resultado, TAM);
                break;

            case 9:
                mostrar_primos(vetor);
                break;

            case 10:
                gerar_produto_vetores(vetor, matriz_prod);
                produto_gerado = 1;
                break;

            case 11:
                if (!produto_gerado) {
                    printf("Matriz produto ainda nao gerada. A gerar primeiro...\n");
                    gerar_produto_vetores(vetor, matriz_prod);
                    produto_gerado = 1;
                }
                calcular_transposta(matriz_prod, transposta);
                break;

            case 0:
                printf("A sair do programa...\n");
                break;

            default:
                printf("Opcao invalida! Escolha entre 0 e 11.\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}