#include <iostream>
#include <memory>
#include <vector>

using namespace std;

unique_ptr<vector<int>> create_unique(){
    unique_ptr<vector<int>> c;
    return c;
}

shared_ptr <vector <int>> create (){
   auto p1 = make_shared <vector<int>> ();
   return p1;
}


void insert(weak_ptr <vector <int>> p2, int value){
    if (shared_ptr<vector<int>> a = p2.lock()){
        a->push_back(value);
    }
}


void imprime(weak_ptr <vector <int>> p3){
   if (shared_ptr<vector<int>> b = p3.lock()){
      for (auto x : *b){
            cout << x << endl;
        }        
    }
}


int main(){

  auto a = create ();
  insert (a, 27);
  imprime (a);
  
  unique_ptr<vector<int>> b(create_unique());
  
}