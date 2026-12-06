#ifndef BINARY_TREE_H
#define BINARY_TREE_H

typedef struct no {
    char valor;
    struct no *esquerda;
    struct no *direita;
} t_binary_tree;

int criar_arvore(t_binary_tree **raiz, char *texto);
void destruir_arvore(t_binary_tree *raiz);
void imprimir_pre_ordem(t_binary_tree *raiz);
void imprimir_em_ordem(t_binary_tree *raiz);
void imprimir_pos_ordem(t_binary_tree *raiz);
void imprimir_arvore(t_binary_tree *raiz);

#endif