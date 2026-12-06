// Trabalho Pratico 05 - Arvore Binaria
#include <stdio.h>
#include <string.h>
#include "binary_tree.h"

#define TAM_LINHA 50000
#define TAM_COMANDO 20

// tira espacos, tabs e quebras de linha do texto
void limpar_texto(char *texto) {
    int j = 0;
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] != ' ' && texto[i] != '\t' && texto[i] != '\r') {
            texto[j] = texto[i];
            j++;
        }
    }
    texto[j] = '\0';
}

// separa a linha em comando e argumento, retorna 0 se a linha esta vazia
int separar_linha(char *linha, char *comando, char *argumento) {
    argumento[0] = '\0';
    if (sscanf(linha, "%19s %[^\n]", comando, argumento) < 1) {
        return 0;
    }
    limpar_texto(argumento);
    return 1;
}

void mostrar_altura(t_binary_tree *raiz, char valor) {
    t_binary_tree *no = buscar_no(raiz, valor);

    if (no == NULL) {
        printf("invalid\n");
    } else {
        printf("%d\n", altura(no));
    }
}

int executar_comando(t_binary_tree **raiz, char *comando, char *argumento) {
    if (strcmp(comando, "create") == 0) {
        if (!criar_arvore(raiz, argumento)) {
            printf("invalid\n");
        }
    } else if (strcmp(comando, "pre") == 0) {
        imprimir_pre_ordem(*raiz);
    } else if (strcmp(comando, "in") == 0) {
        imprimir_em_ordem(*raiz);
    } else if (strcmp(comando, "post") == 0) {
        imprimir_pos_ordem(*raiz);
    }else if (strcmp(comando, "print") == 0) {
        imprimir_arvore(*raiz);
    }else if (strcmp(comando, "height") == 0) {
        mostrar_altura(*raiz, argumento[0]);
    }else if (strcmp(comando, "exit") == 0) {
        return 0;
    }
    return 1;
}


int main() {
    t_binary_tree *raiz = NULL;
    char linha[TAM_LINHA];
    char argumento[TAM_LINHA];
    char comando[TAM_COMANDO];
    int continuar = 1;

    while (continuar && fgets(linha, TAM_LINHA, stdin) != NULL) {
        if (separar_linha(linha, comando, argumento)) {
            continuar = executar_comando(&raiz, comando, argumento);
        }
    }

    destruir_arvore(raiz);
    return 0;
}