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

// imprime o valor, com espaco antes se nao for o primeiro
void imprimir_valor(char valor, int *impressos) {
    if (*impressos > 0) {
        printf(" ");
    }
    printf("%c", valor);
    (*impressos)++;
}

void visitar_pre_ordem(t_binary_tree *no, int *impressos) {
    if (no == NULL) {
        return;
    }
    imprimir_valor(no->valor, impressos);
    visitar_pre_ordem(no->esquerda, impressos);
    visitar_pre_ordem(no->direita, impressos);
}

void visitar_em_ordem(t_binary_tree *no, int *impressos) {
    if (no == NULL) {
        return;
    }
    visitar_em_ordem(no->esquerda, impressos);
    imprimir_valor(no->valor, impressos);
    visitar_em_ordem(no->direita, impressos);
}

void visitar_pos_ordem(t_binary_tree *no, int *impressos) {
    if (no == NULL) {
        return;
    }
    visitar_pos_ordem(no->esquerda, impressos);
    visitar_pos_ordem(no->direita, impressos);
    imprimir_valor(no->valor, impressos);
}

void imprimir_pre_ordem(t_binary_tree *raiz) {
    int impressos = 0;
    visitar_pre_ordem(raiz, &impressos);
    printf("\n");
}

void imprimir_em_ordem(t_binary_tree *raiz) {
    int impressos = 0;
    visitar_em_ordem(raiz, &impressos);
    printf("\n");
}

void imprimir_pos_ordem(t_binary_tree *raiz) {
    int impressos = 0;
    visitar_pos_ordem(raiz, &impressos);
    printf("\n");
}

void imprimir_nivel(t_binary_tree *no, int nivel) {
    if (no == NULL) {
        return;
    }
    imprimir_nivel(no->direita, nivel + 1);
    for (int i = 0; i < nivel * ESPACOS_POR_NIVEL; i++) {
        printf(" ");
    }
    printf("%c\n", no->valor);
    imprimir_nivel(no->esquerda, nivel + 1);
}

void imprimir_arvore(t_binary_tree *raiz) {
    imprimir_nivel(raiz, 0);
}

t_binary_tree *buscar_no(t_binary_tree *raiz, char valor) {
    if (raiz == NULL || raiz->valor == valor) {
        return raiz;
    }
    t_binary_tree *achado = buscar_no(raiz->esquerda, valor);
    if (achado != NULL) {
        return achado;
    }
    return buscar_no(raiz->direita, valor);
}

// altura de uma folha e 0
int altura(t_binary_tree *no) {
    if (no == NULL) {
        return -1;
    }
    int altura_esquerda = altura(no->esquerda);
    int altura_direita = altura(no->direita);

    if (altura_esquerda > altura_direita) {
        return altura_esquerda + 1;
    }
    return altura_direita + 1;
}