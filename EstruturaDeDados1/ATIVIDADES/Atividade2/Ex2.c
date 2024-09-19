#include <stdio.h>
#include <stdlib.h>

int main () {

    //declarando variaveis
	unsigned short int tamanho, line, col; //unsigned eh usada para numeros positivos

    //laço
	while (1) {

		scanf("%hd", &tamanho);
		short matriz[tamanho][tamanho];

		if (tamanho == 0)
			return 0;

		for(line = 0; line < tamanho; line++)
			for(col = 0; col < tamanho; col++)
			{
				if (line == col)
					matriz[line][col] = 1;
				if (line < col)
					matriz[line][col] = col - line + 1;
				if (line > col)
					matriz[line][col] = line - col + 1;
			}


		//laço que imprime a matriz
		for (line = 0; line < tamanho; line++) {
			for (col = 0; col < tamanho; col++) {
				if (col == 0){
					printf("%3hd", matriz[line][col]);
                } else {
					printf(" %3hd", matriz[line][col]);
                }
            }

			printf("\n");
		}
		printf("\n");
	}
\
    return 0;
}