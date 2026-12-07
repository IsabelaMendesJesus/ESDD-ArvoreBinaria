#ifndef ARVORE_H
#define ARVORE_H

typedef struct t_binary_tree t_binary_tree;

struct t_binary_tree {
    char rotulo;
    t_binary_tree *esquerda;
    t_binary_tree *direita;
};

int criar_arvore( const char *expressao, t_binary_tree **arvore);
void destruir_arvore(t_binary_tree *arvore);
void pre_ordem(const t_binary_tree *arvore);
void in_ordem(const  t_binary_tree *arvore);
void pos_ordem(const t_binary_tree *arvore);
void imprimir_arvore(const t_binary_tree *arvore);
t_binary_tree *buscar_arvore( t_binary_tree *arvore, char rotulo);
int altura_arvore(const t_binary_tree *no);

#endif