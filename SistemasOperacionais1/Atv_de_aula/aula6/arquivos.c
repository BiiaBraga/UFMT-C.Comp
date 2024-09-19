//bibliotecas
#include <stdio.h>
#include <unistd.h>

//main
int main(){
    char buff[255];
    int n;

    while ((n = read(0, buff, 255)) > 0){
        write(1, buff, n);
    }
}