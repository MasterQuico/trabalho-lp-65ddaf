#define TAM 10
#define MIN_VAL 1
#define MAX_VAL 1000

void mostrar_ajuda(void) {
    printf("Este programa lÃª 10 inteiros entre %d e %d e permite:\n", MIN_VAL, MAX_VAL);
    printf("Identificar o maximo do vetor\n");
    printf("Somar a 1a metade do vetor com a 2a metade\n");
    printf("Devolver valores maiores que 2 e divisiveis por 5\n");
    printf("Mostrar esta pagina de ajuda\n");
    printf("[Extra] Ler novo vetor e somar 1o vetor + 2 * 2o vetor\n");
    printf("[Extra] Identificar numeros primos no vetor inicial\n");
    printf("[Extra] Vetor aleatorio 1x10, produto 10x10 e transposta\n");
    printf("Sair do programa\n");

}

void ler_vetor(int vetor [TAM]) {
    int valor;
    for (int i = 0; i < TAM; i++) {
        while (1) {
            printf("Elemento [%d/10] (entre %d e %d): ", i + 1, MIN_VAL, MAX_VAL);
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

int calcular_maximo(const int vetor[TAM]) {
    int max = vetor[0];
    for (int i = 1; i < TAM; i++) {
        if (vetor[i] > max) {
            max = vetor[i];
        }
    }
    return max;
}

void somar_metades(const int vetor[TAM], int resultado[TAM / 2]) {
    int metade = TAM / 2;
    for (int i = 0; i < metade; i++) {
        resultado[i] = vetor[i] + vetor[i + metade];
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

void produto_vetores(const int vetor[TAM]) {
    int aleatorio[TAM];
    int matriz[TAM][TAM];
    int transposta[TAM][TAM];

    for (int i = 0; i < TAM; i++) {
        aleatorio[i] = (rand() % (MAX_VAL - MIN_VAL + 1));
    }

    printf("Vetor 1x10 aleatorio gerado:\n");
    imprimir_vetor(aleatorio, TAM);

    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            matriz[i][j] = vetor[i] * aleatorio[j];
            transposta[j][i] = matriz[i][j];
        }
    }
    printf("Matriz produto:\n");
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            printf("%d ", matriz[i][j]);
        }
        printf("\n");
    }
    printf("Transposta:\n");
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            printf("%d ", transposta[i][j]);
        }
        printf("\n");
    }
}
