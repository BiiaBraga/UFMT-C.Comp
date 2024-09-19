//9.

void troca (int *x, int *y){
   int t;
   
   t = *x;
   *x = *y ;
   *y = t;

}

int main(){
    int a,b;

    cout << "Inisra uos valor a serem trocados: " << endl;
    cin >> a >> b;

    cout << "Os valores " << a << " e " << b << " se tornaram ";

    troca(&a,&b);

    cout << a << " e " << b << ", respectivamente." << endl;
}                   
