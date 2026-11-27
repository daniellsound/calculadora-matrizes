#include <stdio.h>

#define MAX 10
#define MAX_MAT 10

void limparBuffer() {
    while (getchar() != '\n') {
    }
}

int ehZero(float x) {
    if (x < 0.00001 && x > -0.00001) {
        return 1;
    }
    return 0;
}

int lerInteiro(char texto[], int min, int max) {
    int valor, ok;

    do {
        printf("%s", texto);
        ok = scanf("%d", &valor);
        if (ok != 1) {
            limparBuffer();
            printf("Entrada invalida! Digite um numero inteiro.\n");
        } else if (valor < min || valor > max) {
            printf("Valor invalido! Digite entre %d e %d.\n", min, max);
            ok = 0;
        }
    } while (ok != 1);

    limparBuffer();
    return valor;
}

void lerMatriz(float m[][MAX], int linhas, int colunas) {
    int i, j, ok;

    for (i = 0; i < linhas; i++) {
        for (j = 0; j < colunas; j++) {
            do {
                printf("Elemento [%d][%d]: ", i + 1, j + 1);
                ok = scanf("%f", &m[i][j]);
                if (ok != 1) {
                    limparBuffer();
                    printf("Entrada invalida! Digite um numero.\n");
                }
            } while (ok != 1);
            limparBuffer();
        }
    }
}

int cadastrarMatrizes(float mats[][MAX][MAX], int linhas[], int colunas[]) {
    int qtd, i;

    qtd = lerInteiro("\nQuantas matrizes deseja usar (minimo 2)? ", 2, MAX_MAT);

    for (i = 0; i < qtd; i++) {
        printf("\n--- Matriz %d ---\n", i + 1);
        linhas[i] = lerInteiro("Quantidade de linhas: ", 1, MAX);
        colunas[i] = lerInteiro("Quantidade de colunas: ", 1, MAX);
        lerMatriz(mats[i], linhas[i], colunas[i]);
    }

    return qtd;
}

void exibirMatriz(float m[][MAX], int linhas, int colunas) {
    int i, j;

    for (i = 0; i < linhas; i++) {
        for (j = 0; j < colunas; j++) {
            if (ehZero(m[i][j])) {
                printf("%9.2f ", 0.0);
            } else {
                printf("%9.2f ", m[i][j]);
            }
        }
        printf("\n");
    }
}

void exibirMatrizesCadastradas(float mats[][MAX][MAX], int linhas[], int colunas[], int qtd) {
    int i;

    for (i = 0; i < qtd; i++) {
        printf("\nMatriz %d (%dx%d):\n", i + 1, linhas[i], colunas[i]);
        exibirMatriz(mats[i], linhas[i], colunas[i]);
    }
}

void exibirMenu() {
    printf("\n===== CALCULADORA DE MATRIZES =====\n");
    printf("1 - Adicao\n");
    printf("2 - Subtracao\n");
    printf("3 - Multiplicacao\n");
    printf("4 - Divisao (A x inversa de B)\n");
    printf("5 - Cadastrar novas matrizes\n");
    printf("0 - Sair\n");
}

void copiarMatriz(float origem[][MAX], float destino[][MAX], int linhas, int colunas) {
    int i, j;

    for (i = 0; i < linhas; i++) {
        for (j = 0; j < colunas; j++) {
            destino[i][j] = origem[i][j];
        }
    }
}

int somar(float a[][MAX], int la, int ca, float b[][MAX], int lb, int cb, float r[][MAX]) {
    int i, j;

    if (la != lb || ca != cb) {
        printf("Erro: adicao exige matrizes com as mesmas dimensoes (%dx%d e %dx%d).\n", la, ca, lb, cb);
        return 0;
    }

    for (i = 0; i < la; i++) {
        for (j = 0; j < ca; j++) {
            r[i][j] = a[i][j] + b[i][j];
        }
    }
    return 1;
}

int subtrair(float a[][MAX], int la, int ca, float b[][MAX], int lb, int cb, float r[][MAX]) {
    int i, j;

    if (la != lb || ca != cb) {
        printf("Erro: subtracao exige matrizes com as mesmas dimensoes (%dx%d e %dx%d).\n", la, ca, lb, cb);
        return 0;
    }

    for (i = 0; i < la; i++) {
        for (j = 0; j < ca; j++) {
            r[i][j] = a[i][j] - b[i][j];
        }
    }
    return 1;
}

int multiplicar(float a[][MAX], int la, int ca, float b[][MAX], int lb, int cb, float r[][MAX]) {
    int i, j, k;
    float soma;

    if (ca != lb) {
        printf("Erro: multiplicacao exige colunas da primeira = linhas da segunda (%d e %d).\n", ca, lb);
        return 0;
    }

    for (i = 0; i < la; i++) {
        for (j = 0; j < cb; j++) {
            soma = 0;
            for (k = 0; k < ca; k++) {
                soma = soma + a[i][k] * b[k][j];
            }
            r[i][j] = soma;
        }
    }
    return 1;
}

int inverter(float m[][MAX], int n, float inv[][MAX]) {
    float aux[MAX][2 * MAX];
    int i, j, k;
    float pivo, fator, temp;

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            aux[i][j] = m[i][j];
            if (i == j) {
                aux[i][j + n] = 1;
            } else {
                aux[i][j + n] = 0;
            }
        }
    }

    for (i = 0; i < n; i++) {
        if (ehZero(aux[i][i])) {
            k = i + 1;
            while (k < n && ehZero(aux[k][i])) {
                k++;
            }
            if (k == n) {
                return 0;
            }
            for (j = 0; j < 2 * n; j++) {
                temp = aux[i][j];
                aux[i][j] = aux[k][j];
                aux[k][j] = temp;
            }
        }

        pivo = aux[i][i];
        for (j = 0; j < 2 * n; j++) {
            aux[i][j] = aux[i][j] / pivo;
        }

        for (k = 0; k < n; k++) {
            if (k != i) {
                fator = aux[k][i];
                for (j = 0; j < 2 * n; j++) {
                    aux[k][j] = aux[k][j] - fator * aux[i][j];
                }
            }
        }
    }

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            inv[i][j] = aux[i][j + n];
        }
    }
    return 1;
}

int dividir(float a[][MAX], int la, int ca, float b[][MAX], int lb, int cb, float r[][MAX]) {
    float inversa[MAX][MAX];

    if (lb != cb) {
        printf("Erro: a matriz divisora precisa ser quadrada (a sua e %dx%d).\n", lb, cb);
        return 0;
    }

    if (ca != lb) {
        printf("Erro: dimensoes incompativeis para a divisao (%d colunas em A e %d linhas em B).\n", ca, lb);
        return 0;
    }

    if (inverter(b, lb, inversa) == 0) {
        printf("Erro: a matriz divisora e singular (nao tem inversa).\n");
        return 0;
    }

    return multiplicar(a, la, ca, inversa, lb, cb, r);
}

void executarOperacao(float mats[][MAX][MAX], int linhas[], int colunas[], int qtd, int op) {
    float acum[MAX][MAX], temp[MAX][MAX];
    int la, ca, i, ok;

    copiarMatriz(mats[0], acum, linhas[0], colunas[0]);
    la = linhas[0];
    ca = colunas[0];

    i = 1;
    ok = 1;
    while (i < qtd && ok == 1) {
        if (op == 1) {
            ok = somar(acum, la, ca, mats[i], linhas[i], colunas[i], temp);
        } else if (op == 2) {
            ok = subtrair(acum, la, ca, mats[i], linhas[i], colunas[i], temp);
        } else if (op == 3) {
            ok = multiplicar(acum, la, ca, mats[i], linhas[i], colunas[i], temp);
        } else {
            ok = dividir(acum, la, ca, mats[i], linhas[i], colunas[i], temp);
        }

        if (ok == 1) {
            ca = colunas[i];
            copiarMatriz(temp, acum, la, ca);
        } else {
            printf("A operacao falhou na etapa com a matriz %d.\n", i + 1);
        }
        i++;
    }

    if (ok == 1) {
        printf("\nResultado (%dx%d):\n", la, ca);
        exibirMatriz(acum, la, ca);
    }
}

int main() {
    float mats[MAX_MAT][MAX][MAX];
    int linhas[MAX_MAT], colunas[MAX_MAT];
    int qtd, opcao;

    printf("Bem-vindo a Calculadora de Matrizes!\n");
    qtd = cadastrarMatrizes(mats, linhas, colunas);

    do {
        exibirMatrizesCadastradas(mats, linhas, colunas, qtd);
        exibirMenu();
        opcao = lerInteiro("Escolha uma opcao: ", 0, 5);

        if (opcao >= 1 && opcao <= 4) {
            executarOperacao(mats, linhas, colunas, qtd, opcao);
        } else if (opcao == 5) {
            qtd = cadastrarMatrizes(mats, linhas, colunas);
        }
    } while (opcao != 0);

    printf("Programa encerrado.\n");
    return 0;
}