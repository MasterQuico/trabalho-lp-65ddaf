#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 10
#define MIN -7
#define MAX 28
#define BUF_SIZE 64

void limpar_resto_linha(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Le um inteiro estrito da linha inteira; encerra limpo se receber EOF */
/* Issue #1: Validacao estrita de entrada com fgets e strtol */
int ler_inteiro(const char *prompt, int min, int max) {
    char buf[BUF_SIZE];

    while (1) {
        printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            printf("\nFim de entrada detetado (EOF). A encerrar o programa.\n");
            exit(0);
        }

        /* Se a linha excedeu o buffer, descarta o resto e rejeita */
        if (strchr(buf, '\n') == NULL) {
            limpar_resto_linha();
            printf("Erro: entrada demasiado longa.\n");
            continue;
        }

        char *inicio = buf;
        while (isspace((unsigned char)*inicio)) {
            inicio++;
        }

        if (*inicio == '\0') {
            printf("Erro: entrada vazia. Introduza um numero inteiro.\n");
            continue;
        }

        errno = 0;
        char *fim = NULL;
        long val = strtol(inicio, &fim, 10);

        while (isspace((unsigned char)*fim)) {
            fim++;
        }

        if (*fim != '\0') {
            printf("Erro: caracteres invalidos detetados. Introduza apenas um inteiro.\n");
        } else if (errno == ERANGE || val < min || val > max) {
            printf("Erro: o valor tem de estar entre %d e %d.\n", min, max);
        } else {
            return (int)val;
        }
    }
}

void ler_vetor(int v[N]) {
    char prompt[64];
    for (int i = 0; i < N; i++) {
        snprintf(prompt, sizeof(prompt), "Elemento [%d/%d] (%d a %d): ", i + 1, N, MIN, MAX);
        v[i] = ler_inteiro(prompt, MIN, MAX);
    }
}

void print_vetor(const int v[], int tam) {
    printf("[ ");
    for (int i = 0; i < tam; i++) {
        printf("%d ", v[i]);
    }
    printf("]\n");
}
/* Issue #4: Matriz 10x10 com permutacoes */
void print_matriz(const int m[N][N]) {
    for (int i = 0; i < N; i++) {
        print_vetor(m[i], N);
    }
}
/* Issue #2: Menu interativo e ajuda (--help) */
void mostrar_ajuda(void) {
    printf("\n==================== PAGINA DE AJUDA ====================\n");
    printf("Este programa le %d inteiros entre %d e %d e disponibiliza:\n", N, MIN, MAX);
    printf("  1  - Identificar o maximo do vetor\n");
    printf("  2  - Matriz 10x10 (1a linha original + permutacoes)\n");
    printf("  3  - Somar a 1a metade com a 2a metade do vetor\n");
    printf("  4  - Calcular a tangente (radianos) da 1a metade\n");
    printf("  5  - Listar valores maiores que 2 e divisiveis por 5\n");
    printf("  6  - Ordenar o vetor (exceto 1o e ultimo elementos)\n");
    printf("  7  - Ler 2o vetor e calcular: v1 + 2 * v2\n");
    printf("  8  - Identificar numeros primos no vetor inicial\n");
    printf("  9  - Gerar vetor 1x10 aleatorio e matriz produto 10x10\n");
    printf("  10 - Calcular e mostrar a matriz transposta da anterior\n");
    printf("  11 - Mostrar esta pagina de ajuda\n");
    printf("  0  - Sair do programa\n");
    printf("=========================================================\n");
}
/* Issue #10: Matriz produto 10x10 e transposta */
void gerar_produto(const int v[N], int mat[N][N], int *mat_ok) {
    int aleat[N];
    for (int i = 0; i < N; i++) {
        aleat[i] = rand() % (MAX - MIN + 1) + MIN;
    }
    printf("Vetor 1x10 aleatorio gerado: ");
    print_vetor(aleat, N);

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            mat[i][j] = v[i] * aleat[j];
        }
    }
    *mat_ok = 1;
}

int main(int argc, char *argv[]) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0) {
            mostrar_ajuda();
            return 0;
        }
    }

    srand((unsigned int)time(NULL));

    int v[N], v2[N], mat[N][N], m_aux[N][N];
    int op, mat_ok = 0;

    ler_vetor(v);

    do {
        printf("\n1.Máximo 2.Permutação 3.Metades 4.Tangente 5.Valores > 2 e divisiveis por 5 6.OrdMeio 7.Ler 2o vetor e calcular 8.Primos 9.Vetor 1x10 e matriz produto 10.Transposta 11.Ajuda 0.Sair\n");
        op = ler_inteiro("Opcao: ", 0, 11);

        switch (op) {
            case 1: {
                /* Issue #3: Identificacao do maximo dos vetores */
                int max = v[0];
                for (int i = 1; i < N; i++) {
                    if (v[i] > max) max = v[i];
                }
                printf("Maximo: %d\n", max);
                break;
            }
            case 2: {
                for (int j = 0; j < N; j++) m_aux[0][j] = v[j];
                for (int i = 1; i < N; i++) {
                    for (int j = 0; j < N; j++) m_aux[i][j] = v[j];
                    for (int j = N - 1; j > 0; j--) {
                        int k = rand() % (j + 1);
                        int tmp = m_aux[i][j];
                        m_aux[i][j] = m_aux[i][k];
                        m_aux[i][k] = tmp;
                    }
                }
                printf("Matriz 10x10 com permutacoes:\n");
                print_matriz(m_aux);
                break;
            }
            case 3: {
                /* Issue #5: Soma das metades e tangente */
                int res[N / 2];
                for (int i = 0; i < N / 2; i++) {
                    res[i] = v[i] + v[i + N / 2];
                }
                printf("Soma das metades: ");
                print_vetor(res, N / 2);
                break;
            }
            case 4: {
                printf("Tangentes da 1a metade (rad): [ ");
                for (int i = 0; i < N / 2; i++) {
                    printf("%.3f ", tan((double)v[i]));
                }
                printf("]\n");
                break;
            }
            case 5: {
                /* Issue #6: Filtro > 2 e divisiveis por 5 */
                int achou = 0;
                printf("Maiores que 2 e divisiveis por 5: ");
                for (int i = 0; i < N; i++) {
                    if (v[i] > 2 && v[i] % 5 == 0) {
                        printf("%d ", v[i]);
                        achou = 1;
                    }
                }
                if (!achou) printf("Nenhum encontrado.");
                printf("\n");
                break;
            }
            case 6: {
                /* Issue #7: Ordenacao exceto extremos */
                int aux[N];
                for (int i = 0; i < N; i++) aux[i] = v[i];
                for (int i = 0; i < N - 3; i++) {
                    for (int j = 1; j < N - 2 - i; j++) {
                        if (aux[j] > aux[j + 1]) {
                            int tmp = aux[j];
                            aux[j] = aux[j + 1];
                            aux[j + 1] = tmp;
                        }
                    }
                }
                printf("Ordenado (exceto 1o e ultimo): ");
                print_vetor(aux, N);
                break;
            }
            case 7: {
                /* Issue #8: Calculo de v1 + 2*v2 */
                printf("--- Leitura do 2o vetor ---\n");
                ler_vetor(v2);
                int res[N];
                for (int i = 0; i < N; i++) {
                    res[i] = v[i] + 2 * v2[i];
                }
                printf("Resultado (v1 + 2*v2): ");
                print_vetor(res, N);
                break;
            }
            case 8: {
                /* Issue #9: Identificacao de numeros primos */
                int achou = 0;
                printf("Numeros primos no vetor inicial: ");
                for (int i = 0; i < N; i++) {
                    int p = v[i] > 1;
                    for (int d = 2; d * d <= v[i] && p; d++) {
                        if (v[i] % d == 0) p = 0;
                    }
                    if (p) {
                        printf("%d ", v[i]);
                        achou = 1;
                    }
                }
                if (!achou) printf("Nenhum encontrado.");
                printf("\n");
                break;
            }
            case 9: {
                gerar_produto(v, mat, &mat_ok);
                printf("Matriz produto 10x10:\n");
                print_matriz(mat);
                break;
            }
            case 10: {
                if (!mat_ok) {
                    printf("Matriz produto ainda nao gerada. A gerar agora...\n");
                    gerar_produto(v, mat, &mat_ok);
                }
                for (int i = 0; i < N; i++) {
                    for (int j = 0; j < N; j++) {
                        m_aux[j][i] = mat[i][j];
                    }
                }
                printf("Matriz transposta 10x10:\n");
                print_matriz(m_aux);
                break;
            }
            case 11:
                mostrar_ajuda();
                break;
            case 0:
                printf("A sair...\n");
                break;
        }
    } while (op != 0);

    return 0;
}
