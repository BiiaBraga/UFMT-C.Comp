//2.

int main(){
    string x;
    int y;

    cout << "Insira uma palavra: " << endl;
    cin >> x;

    y = x.size();

    for (int i = y; i >= 0; i--){
       cout << x[i];
    }
}
