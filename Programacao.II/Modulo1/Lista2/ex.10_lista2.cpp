//10.

void incrementa (int *x){
    *x = *x + 1;
}

int main(){
    int a;

    cout << "Inisra um valor: " << endl;
    cin >> a;

    cout << "O valor " << a <<  " se tornou ";

    incrementa(&a);

    cout << a << endl;
} 
