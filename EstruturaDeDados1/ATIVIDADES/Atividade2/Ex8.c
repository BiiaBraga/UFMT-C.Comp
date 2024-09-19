//#include <stdio.h>

int main() {
    int G, A, M, C;
    scanf("%d %d %d %d", &G, &A, &M, &C);

    int cursos[G][A], atividades[A][M], materiais[M][C];
    int i, j, k;

    // lê a tabela de cursos
    for (i = 0; i < G; i++) {
        for (j = 0; j < A; j++) {
            scanf("%d", &cursos[i][j]);
        }
    }

    // lê a tabela de atividades
    for (i = 0; i < A; i++) {
        for (j = 0; j < M; j++) {
            scanf("%d", &atividades[i][j]);
        }
    }

    // lê a tabela de materiais
    for (i = 0; i < M; i++) {
        for (j = 0; j < C; j++) {
            scanf("%d", &materiais[i][j]);
        }
    }

    // calcula o custo de cada curso em cada campus
    int custo[G][C];
    for (i = 0; i < G; i++) {
        for (j = 0; j < C; j++) {
            custo[i][j] = 0;
            for (k = 0; k < A; k++) {
                int qtd_atividades = cursos[i][k];
                int l;
                for (l = 0; l < M; l++) {
                    int qtd_materiais = qtd_atividades * atividades[k][l];
                    custo[i][j] += qtd_materiais * materiais[l][j];
                }
            }
        }
    }

    // imprime a saída
    for (i = 0; i < G; i++) {
        for (j = 0; j < C; j++) {
            printf("%3d", custo[i][j]);
            if (j < C-1) {
                printf(" ");
            }
        }
        printf("\n");
    }

return 0;
}
