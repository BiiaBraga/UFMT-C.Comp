/**
 * @file lex.c
 * @author Beatriz Braga Silva
 *
 * @brief Codificacao do modulo do analisador lexico
 * @version 0.1
 * @date 2023-08-19
 * 
 */

//bibliotecas
#include "lex.h"

/**
 * @brief Processo de inicializacao do lexico. Tem funcao de receber o codigo
 *        de entrada.
 * 
 */
void initLex(const char *filename) {

    // Abra o arquivo para leitura
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        exit(1);
    }

    fseek(file, 0, SEEK_END); // Move o cursor para o final do arquivo
    long file_size = ftell(file); // Obtém o tamanho do arquivo
    fseek(file, 0, SEEK_SET); // Move o cursor de volta para o início do arquivo

    // Aloca espaço para o buffer
    char *file_content = (char*) malloc(file_size + 1);

    // Lê o conteúdo do arquivo para o buffer
    fread(file_content, 1, file_size, file);
    file_content[file_size] = '\0'; // Adiciona o caractere nulo ao final

    fclose(file);

    // Atribua o buffer ao seu ponteiro global "string"
    strcpy(string, file_content);

    // Libere o buffer de conteúdo do arquivo
    free(file_content);

    pos = 0;
}

/**
 * @brief Analisa o proximo comando no código de entrada e retorna estrutura de
 * dados com Token correspondente (ponteiro).
 * 
 * @return type_token* 
 */
type_token *getToken() {

    char buffer[MAX_CHAR];
    int pos_buffer;
    type_token *token;
    
    pos_buffer = 0;
    token = (type_token*) malloc(sizeof(type_token));

    // Consome espacos
    while ( isspace(string[pos]) ) {
        pos++;
    }

    //VERIFICAÇÕES
    
    if ( isdigit(string[pos]) ) { // Verifica se NUMERO

        // constroi buffer com os digitos
        while ( isdigit(string[pos]) ) {
            buffer[pos_buffer++] = string[pos++];
        }

        buffer[pos_buffer] = '\0';
        token->tag = NUM;
        strcpy( token->lexema, buffer ); //copia buffer para lexema


    } else if (string[pos] == PLUS) { //Verifica se PLUS (+)
        token->tag = PLUS;
        strcpy(token->lexema, "+");
        pos++;


    } else if (string[pos] == MINUS) { //Verifica se MINUS (-)
        token->tag = MINUS;
        strcpy(token->lexema, "-");
        pos++;


    } else if (string[pos] == MULT) { //Verifica se MULT (*)
        token->tag = MULT;
        strcpy(token->lexema, "*");
        pos++;


    } else if (string[pos] == DIV) { //Verifica se DIV (/)
        token->tag = DIV;
        strcpy(token->lexema, "/");
        pos++;


    } else if (string[pos] == ENDTOKEN) { //Verifica se FIM DE CADEIA
        token->tag = ENDTOKEN;
        strcpy(token->lexema, "");


    } else { //ERRO
        token->tag = ERROR;
        strcpy(token->lexema, "");
    }

    return token;
}