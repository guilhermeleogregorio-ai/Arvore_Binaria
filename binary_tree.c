#include <stdio.h>
#include <stdlib.h>
#include "binary_tree.h"

#define ESPACOS_POR_NIVEL 3

t_binary_tree *criar_no(char valor) {
    t_binary_tree *no = malloc(sizeof(t_binary_tree));
    if (no == NULL) {
        return NULL;
    }
    no->valor = valor;
    no->esquerda = NULL;
    no->direita = NULL;
    return no;
}

void destruir_arvore(t_binary_tree *raiz) {
    if (raiz == NULL) {
        return;
    }
    destruir_arvore(raiz->esquerda);
    destruir_arvore(raiz->direita);
    free(raiz);
}

// se o proximo caractere for o esperado, avanca e retorna 1
int esperar(char *texto, int *pos, char esperado) {
    if (texto[*pos] != esperado) {
        return 0;
    }
    (*pos)++;
    return 1;
}

int caractere_valido(char c) {
    return c != '\0' && c != '(' && c != ')' && c != ',';
}

// le um no do texto, que pode ser "()" ou "(valor,esquerda,direita)"
// retorna 1 se deu certo e 0 se a expressao esta mal formada
int ler_no(char *texto, int *pos, t_binary_tree **no) {
    *no = NULL;

    if (!esperar(texto, pos, '(')) {
        return 0;
    }
    if (esperar(texto, pos, ')')) {
        return 1;
    }
    if (!caractere_valido(texto[*pos])) {
        return 0;
    }

    t_binary_tree *novo = criar_no(texto[*pos]);
    if (novo == NULL) {
        return 0;
    }
    (*pos)++;

    if (esperar(texto, pos, ',') && ler_no(texto, pos, &novo->esquerda)
        && esperar(texto, pos, ',') && ler_no(texto, pos, &novo->direita)
        && esperar(texto, pos, ')')) {
        *no = novo;
        return 1;
    }
    destruir_arvore(novo);
    return 0;
}

int criar_arvore(t_binary_tree **raiz, char *texto) {
    int pos = 0;
    t_binary_tree *nova;

    if (!ler_no(texto, &pos, &nova) || texto[pos] != '\0') {
        destruir_arvore(nova);
        return 0;
    }
    destruir_arvore(*raiz);
    *raiz = nova;
    return 1;
}