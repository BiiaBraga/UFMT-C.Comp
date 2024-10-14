#include <stdio.h>
#include <limits.h>

// Função para encontrar o subarranjo máximo que atravessa o meio do arranjo
int somaMaximaCruzada(int arranjo[], int esquerda, int meio, int direita) {
    int soma = 0;
    int soma_esquerda = INT_MIN;
    for (int i = meio; i >= esquerda; i--) {
        soma += arranjo[i];
        if (soma > soma_esquerda)
            soma_esquerda = soma;
    }

    soma = 0;
    int soma_direita = INT_MIN;
    for (int i = meio + 1; i <= direita; i++) {
        soma += arranjo[i];
        if (soma > soma_direita)
            soma_direita = soma;
    }

    return soma_esquerda + soma_direita;
}

// Função principal de divisão e conquista
int somaMaximoSubarranjo(int arranjo[], int esquerda, int direita) {
    if (esquerda == direita)
        return arranjo[esquerda];

    int meio = (esquerda + direita) / 2;

    int soma_esquerda = somaMaximoSubarranjo(arranjo, esquerda, meio);
    int soma_direita = somaMaximoSubarranjo(arranjo, meio + 1, direita);
    int soma_cruzada = somaMaximaCruzada(arranjo, esquerda, meio, direita);

    if (soma_esquerda >= soma_direita && soma_esquerda >= soma_cruzada)
        return soma_esquerda;
    else if (soma_direita >= soma_esquerda && soma_direita >= soma_cruzada)
        return soma_direita;
    else
        return soma_cruzada;
}

int main() {
    FILE *arquivo = fopen("valores.txt", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return 1;
    }

    int N;
    fscanf(arquivo, "%d", &N);  // Lê o número de dias
    int valores[N];

    for (int i = 0; i < N; i++) {
        fscanf(arquivo, "%d", &valores[i]);  // Lê cada valor diário
    }

    fclose(arquivo);

    int soma_maxima = somaMaximoSubarranjo(valores, 0, N - 1);
    printf("A soma máxima do subarranjo é: %d\n", soma_maxima);

    return 0;
}
