//------ bibliotecas ------//
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <string.h>
#include <limits.h>
#include <sys/stat.h>
#include <time.h>
#include <dirent.h>

//------- constantes -------//
#define MAX_WORD 100
#define MAX_ARGS 10
#define COMPILE_TIMEOUT 600 // Tempo de timeout em segundos (ex: 10 minutos)

//---- variáveis globais ----//
char caminho[PATH_MAX];  // Buffer para armazenar o CAMINHO

// prototipo das funções
void pwd();
void cd(char*);
void compilacao(const char *nome_do_arquivo);

//-------- funções -------- //

//cabeçalho
void cabecalho(){
    //cabeçalho do shell
    printf("\n\n");
    printf("          P  /_\\  P                               \n");
    printf("         /_\\_|_|_/_\\                             \n");
    printf("     n_n | ||. .|| | n_n         Bem vindo ao      \n");
    printf("     |_|_|nnnn nnnn|_|_|         nosso shell!      \n");
    printf("    |" "  |  |_|  |"  " |                          \n");
    printf("    |_____| ' _ ' |_____|                          \n");
    printf("          \\__|_|__/                               \n");
    printf("\n\n");
}

//pwd
void pwd(){
    char dir[PATH_MAX];  // Buffer para armazenar o caminho do diretório

    if (getcwd(dir, sizeof(dir)) != NULL) {
        printf("%s\n", dir);  // Imprime o diretório atual
    } else {
        perror("Erro ao obter o diretório");  // Exibe mensagem de erro, se houver falha
    }
}

//cd
void cd(char *path) {

    if (chdir(path) != 0){ 
        printf("Caminho inválido!\n");
    }else{
        printf("Consegui entrar no diretório!\n");
    }
}

//compilação (./)
void compilacao(const char *nome_do_arquivo) {
    char nome_arquivo_c[MAX_WORD];
    char nome_arquivo_executavel[MAX_WORD];
    struct stat st_c, st_executavel;
    int pid;

    // Constrói o nome do arquivo .c
    snprintf(nome_arquivo_c, sizeof(nome_arquivo_c), "%s.c", nome_do_arquivo);
    // Constrói o nome do arquivo executável
    snprintf(nome_arquivo_executavel, sizeof(nome_arquivo_executavel), "./%s", nome_do_arquivo);

    // Verifica se o arquivo executável já existe
    if (stat(nome_arquivo_executavel, &st_executavel) == 0) {
        
        // Verifica se o arquivo .c existe
        if (stat(nome_arquivo_c, &st_c) < 0) {
            fprintf(stderr, "Arquivo fonte %s não encontrado.\n", nome_arquivo_c);
            exit(1);
        }

        // Compara as datas de modificação dos arquivos .c e executável
        if (difftime(st_c.st_mtime, st_executavel.st_mtime) <= 0) {
            // Se o arquivo executável é mais recente ou igual, apenas executa
            printf("O arquivo %s já está atualizado. Executando...\n", nome_do_arquivo);
            execlp(nome_arquivo_executavel, nome_do_arquivo, NULL);
            perror("Erro ao executar o arquivo");
            exit(1);

        } else {

            //O arq .c é mais recente de que o programa executavel
            printf("O arquivo %s.c foi modificado. Recompilando...\n", nome_arquivo_c);
            
            // Compila o arquivo .c
            pid = fork();
            if (pid < 0) {
                perror("fork falhou");
                exit(1);
            } else if (pid == 0) {
                // Processo filho
                execlp("gcc", "gcc", nome_arquivo_c, "-o", nome_do_arquivo, NULL);
                perror("Erro ao compilar");
                exit(1);

            } else {
                // Processo pai
                wait(NULL); // Espera o processo filho terminar

                // Executa o arquivo compilado
                execlp(nome_arquivo_executavel, nome_do_arquivo, NULL);
                perror("Erro ao executar o arquivo compilado");
                exit(1);

            }
        }

    } else {

        // Chegou aqui pq o arq .o não existe
        // Verifica se o arquivo .c existe
        if (stat(nome_arquivo_c, &st_c) < 0) {
            fprintf(stderr, "Arquivo não encontrado.\n");
            exit(1);
        }

        // Compila o arquivo .c
        pid = fork();
        if (pid < 0) {
            perror("fork falhou");
            exit(1);
        } else if (pid == 0) {
            // Processo filho
            execlp("gcc", "gcc", nome_arquivo_c, "-o", nome_do_arquivo, NULL);
            perror("Erro ao compilar");
            exit(1);

        } else {
            // Processo pai
            wait(NULL); // Espera o processo filho terminar

            // Executa o arquivo compilado
            execlp(nome_arquivo_executavel, nome_do_arquivo, NULL);
            perror("Erro ao executar o arquivo compilado");
            exit(1);

        }
        
    }
}

//main
int main() {

    //cabeçalho do shell
    cabecalho();

    char input[MAX_WORD];
    char *argumento[MAX_ARGS];

    while (1) {

        // Entrada do comando
        printf("> ");
        fgets(input, MAX_WORD, stdin);
        
        // Remove o '\n' do final da string
        input[strcspn(input, "\n")] = 0;

        // Divide o input em comando e argumentos
        int i = 0;
        argumento[i] = strtok(input, " ");
        while (argumento[i] != NULL && i < MAX_ARGS - 1) {
            i++;
            argumento[i] = strtok(NULL, " ");
        }
        argumento[i] = NULL; // O último argumento deve ser NULL para execvp

        //pwd
        if (strcmp(argumento[0], "pwd") == 0) {
            pwd();

        //cd
        } else if (strcmp(argumento[0], "cd") == 0) {
            cd(argumento[1]);
        
        //CAMINHO=
        }else if(strncmp(argumento[0], "CAMINHO=", 8) == 0){
                    
            printf("IDENTIFIQUEI O CAMINHO=\n");

            if (argumento[0][9] != '\0') {
                setenv("CAMINHO", argumento[0]+8, 1);
                printf("CAMINHO definido para: %s\n", getenv("CAMINHO"));
                char *valor_caminho = getenv("CAMINHO");
                printf("verificando CAMINHO atual: %s\n", valor_caminho);  // Exibe o valor da variável de ambiente
            } else {
                printf("Por favor, forneça um diretório para o CAMINHO.\n");
            }
                                    
        //$CAMINHO
        }else if(strcmp(argumento[0], "$CAMINHO") == 0){

            char *valor_caminho = getenv("CAMINHO");

            if (valor_caminho != NULL) {
                printf("CAMINHO atual: %s\n", valor_caminho);
            } else {
                printf("CAMINHO não está definido.\n");
            }

        //outros códigos
        } else {
            
            // Cria um processo filho
            int pid = fork();

            if (pid < 0) {
                fprintf(stderr, "fork falhou!\n");
                exit(1);

            } else if (pid == 0) {
                // Código do filho

                //ls
                if (strcmp(argumento[0], "ls") == 0) {
                    execvp("/bin/ls", argumento);
                //date
                } else if(strcmp(argumento[0], "date") == 0){
                    execvp("/bin/date", argumento);
                //compilação (./)
                } else if(strstr(argumento[0], "./") == argumento[0]){
                    compilacao(argumento[0] + 2); 

                //rm
                } else if(strcmp(argumento[0], "rm") == 0){
                    execvp("/bin/rm", argumento); 

                //clear
                } else if(strcmp(argumento[0], "clear") == 0){
                    execvp("/bin/clear", argumento);
                //touch
                } else if(strcmp(argumento[0], "touch") == 0){
                    execlp("touch", "touch", argumento[1], NULL);

                //mkdir
                } else if(strcmp(argumento[0], "mkdir") == 0){
                    execlp("mkdir", "mkdir", argumento[1], NULL);

                //comando não encontrado
                } else {
                    printf("Comando não encontrado!\n");
                }
                exit(0); // Certifica-se que o filho vai terminar após executar o comando

            } else {
                // Pai espera o filho terminar
                wait(NULL);
            }

         }
    }

    return 0;
}
