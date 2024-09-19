//6.

struct retangulo {
    int altura, largura;
};

int area (retangulo a){
    
    int produto;

    produto = a.altura * a.largura;

 return produto;

}

int main(){
    retangulo b;

    cout << "Insira a altura: " << endl;
    cin >> b.altura;

    cout << "Insira a largura: " << endl;
    cin >> b.largura;

    cout << area(b);
}
