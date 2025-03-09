// Bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/utsname.h>
#include <signal.h>

// Constantes
#define CMD_SIZE 512
#define DIR_SIZE 4096
#define HOSTNAME_SIZE 255
#define MAX_ARGS 64

// Variáveis Globais
char cmd[CMD_SIZE];
char dir[DIR_SIZE];
char *argv[MAX_ARGS];
int pid;
char shorthostname[HOSTNAME_SIZE];
char *s = NULL;

// Funções ----------------------------------------------

// Função para sair do shell
void exit_shell() {
    exit(EXIT_SUCCESS);
}

// Função para atualizar a variável de ambiente PATH com base na variável CAMINHO
void update_path() {
    char *caminho = getenv("CAMINHO");
    if (caminho != NULL) {
        char *pathAtual = getenv("PATH");
        char novoPath[DIR_SIZE];
        snprintf(novoPath, sizeof(novoPath), "%s:%s", caminho, pathAtual);
        setenv("PATH", novo_path, 1);
    } else {
        // Se a variável CAMINHO não estiver definida, use apenas o diretório atual.
        char currentDir[DIR_SIZE];
        if (getcwd(currentDir, sizeof(currentDir)) != NULL) {
            setenv("PATH", currentDir, 1);
        } else {
            perror("Erro ao obter diretório atual");
        }
    }
}

// Manipulador de sinal para SIGCHLD
void sigchld_handler(int signal) {
    int status;
    pid_t child_pid;

    while ((child_pid = waitpid(-1, &status, WNOHANG)) > 0) {
        if (WIFEXITED(status)) {
            // O processo filho terminou normalmente
            printf("Processo filho %d terminou com código de saída %d\n", child_pid, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            // O processo filho terminou devido a um sinal
            printf("Processo filho %d terminou devido ao sinal %d\n", child_pid, WTERMSIG(status));
        }
    }
}


// Função para executar um comando, possivelmente com pipes e em segundo plano
void execute_command(char *command) {
    int background = 0;

    if (command[strlen(command) - 1] == '&') {
        background = 1;
        command[strlen(command) - 1] = '\0';
    }

    char *pipeToken = strtok(command, "|");
    char *command1 = pipeToken;
    char *command2 = strtok(NULL, "|");

    if (command1 != NULL && strcmp(command1, "cd") == 0) {
        // Comando interno "cd"
        char *newDir = strtok(NULL, " ");
        if (newDir != NULL) {
            if (chdir(newDir) != 0) {
                perror("Erro ao mudar de diretório");
            }
        } else {
            // Se o diretório não for especificado, volte para o diretório inicial.
            chdir(getenv("HOME"));
        }
    } else if (command1 != NULL && strcmp(command1, "pwd") == 0) {
        // Comando interno "pwd"
        char currentDir[DIR_SIZE];
        if (getcwd(currentDir, sizeof(currentDir)) != NULL) {
            printf("%s\n", currentDir);
        } else {
            perror("Erro ao obter diretório atual");
        }
    } else {
        // Comandos externos ou com pipe
        if (command2 != NULL) {
            int pipefd[2];
            pipe(pipefd);

            pid = fork();
            if (pid == 0) {
                dup2(pipefd[1], STDOUT_FILENO);
                close(pipefd[0]);
                argv[0] = strtok(command1, " ");
                int i = 1;
                while ((argv[i] = strtok(NULL, " ")) != NULL && i < MAX_ARGS - 1) {
                    i++;
                }
                argv[i] = NULL;

                if (execvp(argv[0], argv) != 0) {
                    perror("Erro ao executar o comando");
                    exit_shell();
                }
            } else {
                wait(NULL);
                dup2(pipefd[0], STDIN_FILENO);
                close(pipefd[1]);
                argv[0] = strtok(command2, " ");
                int i = 1;
                while ((argv[i] = strtok(NULL, " ")) != NULL && i < MAX_ARGS - 1) {
                    i++;
                }
                argv[i] = NULL;

                if (execvp(argv[0], argv) != 0) {
                    perror("Erro ao executar o comando");
                    exit_shell();
                }
            }
        } else {
            argv[0] = strtok(command1, " ");
            int i = 1;
            while ((argv[i] = strtok(NULL, " ")) != NULL && i < MAX_ARGS - 1) {
                i++;
            }
            argv[i] = NULL;

            pid = fork();
            if (pid == 0) {
                if (execvp(argv[0], argv) != 0) {
                    perror("Erro ao executar o comando");
                    exit_shell();
                }
            } else {
                if (!background)
                    wait(NULL);
            }
        }
    }
}


int main(void) {

    signal(SIGCHLD, sigchld_handler);

    update_path();

    while (1) {
        gethostname(shorthostname, HOSTNAME_SIZE);
        s = strchr(shorthostname, '.');
        if (!s)
            s = shorthostname;
        *s = '\0';
        printf("%s@%s$ ", getenv("USER"), shorthostname);

        fgets(cmd, sizeof(cmd), stdin);
        cmd[strlen(cmd) - 1] = '\0';

        if (strcmp(cmd, "exit") == 0)
            exit_shell();
        else {
            execute_command(cmd);
        }
    }

    return 0;
}
