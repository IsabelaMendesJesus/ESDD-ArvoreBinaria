#include <stdio.h>
#include <stdlib.h>
#include "arvore.h"

#define ESPACOS_NIVEL 3

static t_binary_tree *criar_no(char rotulo){
    t_binary_tree *no = malloc(sizeof(t_binary_tree));
    if (no == NULL)
        return NULL;
    no->rotulo = rotulo;
    no->esquerda = NULL;
    no->direita = NULL;
    return no;
}

static int consumir(const char **texto, char esperado){
    if( **texto != esperado)
        return 0;
    (*texto)++;
    return 1;
}

static int analisar_arvore(const char **texto, t_binary_tree **raiz);

static int analisar_filhos(const char **texto, t_binary_tree *no){
    return consumir(texto, ',') && analisar_arvore(texto, &no->esquerda)
        && consumir(texto, ',') && analisar_arvore(texto, &no->direita) && consumir(texto, ')');
}

static int analisar_arvore(const char **texto, t_binary_tree **raiz){
    char rotulo;

    *raiz = NULL;
    if(!consumir(texto, '('))
        return 0;
    if(consumir(texto, ')'))
        return 1;

    rotulo = **texto;
    if(rotulo == '\0' || rotulo == '(' || rotulo == ')' || rotulo == ',')
        return 0;
    (*texto)++;

    *raiz = criar_no(rotulo);
    if( *raiz == NULL)
        return 0;
    if(analisar_filhos(texto, *raiz))
        return 1;

    destruir_arvore(*raiz);
    *raiz = NULL;
    return 0;
}

int criar_arvore(const char *expressao, t_binary_tree **arvore){
    const char *texto = expressao;
    t_binary_tree *nova;

    if(!analisar_arvore(&texto, &nova))
        return 0;
    if(*texto != '\0') {
        destruir_arvore(nova);
        return 0;
    }
    destruir_arvore(*arvore);
    *arvore = nova;
    return 1;
}

void destruir_arvore(t_binary_tree *arvore){
    if(arvore == NULL)
        return;
    destruir_arvore(arvore->esquerda);
    destruir_arvore(arvore->direita);
    free(arvore);
}

void pre_ordem(const t_binary_tree *arvore){
    if( arvore == NULL)
        return;
    printf("%c ", arvore->rotulo);
    pre_ordem(arvore->esquerda);
    pre_ordem(arvore->direita);
}

void in_ordem(const t_binary_tree *arvore){
    if(arvore == NULL)
        return;
    in_ordem(arvore->esquerda);
    printf("%c ", arvore->rotulo);
    in_ordem(arvore->direita);
}

void pos_ordem(const t_binary_tree *arvore){
    if(arvore == NULL)
        return;
    pos_ordem(arvore->esquerda);
    pos_ordem(arvore->direita);
    printf("%c ", arvore->rotulo);
}

static void imprimir_nivel(const t_binary_tree *no, int nivel){
    if (no == NULL)
        return;
    imprimir_nivel(no->direita, nivel + 1);
    printf("%*s%c\n", nivel * ESPACOS_NIVEL, "", no->rotulo);
    imprimir_nivel(no->esquerda, nivel + 1);
}

void imprimir_arvore(const t_binary_tree *arvore){
    imprimir_nivel(arvore, 0);
}

t_binary_tree *buscar_arvore(t_binary_tree *arvore, char rotulo){
    t_binary_tree *encontrado;
    if(arvore == NULL)
        return NULL;
    if(arvore->rotulo == rotulo)
        return arvore;
    encontrado = buscar_arvore(arvore->esquerda, rotulo);
    if(encontrado != NULL)
         return encontrado;
    return buscar_arvore(arvore->direita, rotulo);
}

int altura_arvore(const t_binary_tree *no){
    int altura_esquerda, altura_direita;
    if(no == NULL)
        return -1;
    altura_esquerda = altura_arvore(no->esquerda);
    altura_direita = altura_arvore(no->direita);
    return 1 + (altura_esquerda > altura_direita ? altura_esquerda : altura_direita);
}