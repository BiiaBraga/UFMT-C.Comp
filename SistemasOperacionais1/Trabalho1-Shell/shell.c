//------ bibliotecas ------//
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

//------- constantes -------//
#define MAX_WORD 100
#define MAX_ARGS 10
#define COMPILE_TIMEOUT 600

//---- variáveis globais ----//
char caminho[4096];  // Buffer para armazenar o CAMINHO

// prototipo das funções
void pwd();
void cd(char*);
void compilacao(const char*);
void executar_com_pipe(char *comando1[], char *comando2[]);
void dividir_comando(char *comando, char *comando1[], char *comando2[]);

//-------- funções -------- //

//cabeçalho
void cabecalho(){

    //cabeçalho do shell
    printf("\n\n");
    printf("          P  /_\\  P                                           \n");
    printf("         /_\\_|_|_/_\\                                         \n");
    printf("     n_n | ||. .|| | n_n              Bem vindo ao             \n");
    printf("     |_|_|nnnn nnnn|_|_|              nosso shell!             \n");
    printf("    |" "  |  |_|  |"  " |                                      \n");
    printf("    |_____| ' _ ' |_____|    By: Beatriz Braga e Lucas Silva   \n");
    printf("          \\__|_|__/                                           \n");
    printf("\n\n");
}

//pwd
void pwd(){
    char dir[4096];  // Buffer para armazenar o caminho do diretório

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
        //printf("Consegui entrar no diretório!\n");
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

// Função para executar comando com pipe
void executar_com_pipe(char *comando1[], char *comando2[]) {
    int pipefd[2];
    pid_t pid1, pid2;

    if (pipe(pipefd) == -1) {
        perror("Falha ao criar pipe");
        exit(EXIT_FAILURE);
    }

    pid1 = fork();
    if (pid1 == -1) {
        perror("Falha ao criar o primeiro processo");
        exit(EXIT_FAILURE);
    }

    if (pid1 == 0) {
        // Primeiro processo (comando1)
        close(pipefd[0]);  // Fecha a leitura do pipe
        dup2(pipefd[1], STDOUT_FILENO);  // Redireciona a saída padrão para o pipe
        close(pipefd[1]);  // Fecha a escrita do pipe
        execvp(comando1[0], comando1);  // Executa o comando
        perror("Erro ao executar o primeiro comando");
        exit(EXIT_FAILURE);
    }

    pid2 = fork();
    if (pid2 == -1) {
        perror("Falha ao criar o segundo processo");
        exit(EXIT_FAILURE);
    }

    if (pid2 == 0) {
        // Segundo processo (comando2)
        close(pipefd[1]);  // Fecha a escrita do pipe
        dup2(pipefd[0], STDIN_FILENO);  // Redireciona a entrada padrão para o pipe
        close(pipefd[0]);  // Fecha a leitura do pipe
        execvp(comando2[0], comando2);  // Executa o comando
        perror("Erro ao executar o segundo comando");
        exit(EXIT_FAILURE);
    }

    // Processo pai
    close(pipefd[0]);
    close(pipefd[1]);
    waitpid(pid1, NULL, 0);  // Espera o primeiro processo terminar
    waitpid(pid2, NULL, 0);  // Espera o segundo processo terminar
}

// Função para dividir o comando em partes quando ocorre um pipe
void dividir_comando(char *comando, char *comando1[], char *comando2[]) {
    char *parte1 = strtok(comando, "|");
    char *parte2 = strtok(NULL, "|");

    // Divide a primeira parte em argumentos
    int i = 0;
    comando1[i] = strtok(parte1, " ");
    while (comando1[i] != NULL) {
        i++;
        comando1[i] = strtok(NULL, " ");
    }

    // Divide a segunda parte em argumentos
    i = 0;
    comando2[i] = strtok(parte2, " ");
    while (comando2[i] != NULL) {
        i++;
        comando2[i] = strtok(NULL, " ");
    }
}

// ------- main ------- //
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
        if (strcmp(input,"\n") == 0){
            //printf("O comando foi só um enter\n");
            continue;
        } else {
            input[strcspn(input, "\n")] = 0;
        }

        // Verifica se contém um pipe
        if (strchr(input, '|') != NULL) {
            //printf("IDENTIFIQUEI O PIPE\n");
            char *comando1[MAX_ARGS], *comando2[MAX_ARGS];
            dividir_comando(input, comando1, comando2);
            executar_com_pipe(comando1, comando2);
            continue;
        }

        // Divide o input em comando e argumentos
        int i = 0;
        argumento[i] = strtok(input, " ");
        while (argumento[i] != NULL && i < MAX_ARGS - 1) {
            i++;
            argumento[i] = strtok(NULL, " ");
        }
        argumento[i] = NULL;

        //pwd
        if (strcmp(argumento[0], "pwd") == 0) {
            pwd();

        //cd
        } else if (strcmp(argumento[0], "cd") == 0) {
            cd(argumento[1]);
        
        //CAMINHO=
        }else if(strncmp(argumento[0], "CAMINHO=", 8) == 0){
                    
            //printf("IDENTIFIQUEI O CAMINHO=\n");

            if (argumento[0][9] != '\0') {
                setenv("CAMINHO", argumento[0]+8, 1);
                //printf("CAMINHO definido para: %s\n", getenv("CAMINHO"));
                char *valor_caminho = getenv("CAMINHO");
                //printf("verificando CAMINHO atual: %s\n", valor_caminho);  // Exibe o valor da variável de ambiente
            } else {
                printf("Por favor, forneça um diretório para o CAMINHO.\n");
            }
                                    
        //$CAMINHO
        }else if(strcmp(argumento[0], "$CAMINHO") == 0){

            char *valor_caminho = getenv("CAMINHO");

            if (valor_caminho != NULL) {
                printf(" %s\n", valor_caminho);
            } else {
                printf("CAMINHO não está definido.\n");
            }

        //outros comandos
        } else {
            
            // Cria um processo filho
            int pid = fork();

            if (pid < 0) {
                fprintf(stderr, "fork falhou!\n");
                exit(1);

            } else if (pid == 0) {
                // Código do filho

                char *caminho_comandos = getenv("CAMINHO");
                //verifica se CAMINHO foi definido ou não
                if (caminho_comandos != NULL) {
                    char caminho_cmd[256];

                    snprintf(caminho_cmd, sizeof(caminho_cmd), "%s/%s", caminho_comandos, argumento[0]);
                    // Executa o comando, de modo que procura o programa no caminho
                    execv(caminho_cmd, argumento);
                    fprintf(stderr, "%s: comando não encontrado!\n", argumento[0]); // Se execv falhar, imprime o erro

                    exit(0); // Certifica-se que o filho vai terminar após executar o comando

                } else {
                    printf("CAMINHO não foi definido!\n");
                }
                
            } else {
                // Pai espera o filho terminar
                wait(NULL);
            }

         }
    }

    return 0;
}
