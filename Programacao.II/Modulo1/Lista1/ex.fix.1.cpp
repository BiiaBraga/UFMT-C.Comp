#include <iostream>

using namespace std;

int somatorio(int a[], int tamanho){
if (tamanho == 1)
    return a[0];
    
    return a[tamanho-1] + somatorio(a,tamanho-1);   
}

int main (){

    int N;
    int soma, media; 
//Le a quantidade de numeros do teclado
    cout << "Insira a quantidade de numeros: " << endl;
    cin >> N;

    int v[N];

//le os valores que o usuario coloca    
cout << "Insira " << N << " valores: " << endl;

    for (int i = 0; i < N; i++) {       
        cin >> v [i];
    } 
 
//faz a soma e a media aritmetica dos valores


soma = somatorio (v, N);
media = soma / N;

cout << "A soma dos valores eh: " << soma << endl;
cout << "A media aritmetica dos valores eh: " << media << endl;

}