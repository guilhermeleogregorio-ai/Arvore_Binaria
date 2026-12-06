#ifndef BINARY_TREE_H
#define BINARY_TREE_H

typedef struct no {
    char valor;
    struct no *esquerda;
    struct no *direita;
} t_binary_tree;

int criar_arvore(t_binary_tree **raiz, char *texto);
void destruir_arvore(t_binary_tree *raiz);


#endif