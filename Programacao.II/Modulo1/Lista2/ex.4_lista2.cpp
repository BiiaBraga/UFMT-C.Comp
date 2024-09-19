//4.

int main (){
    string line;
    int x;

    getline(cin, line);
    
    for (auto x: line){
      if (!isspace(x)){
      cout << x;
      }
    }
}
