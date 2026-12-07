#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "arvore.h"

static void remover_espacos_finais(char *texto){
    size_t tamanho = strlen(texto);

    while (tamanho > 0 && isspace((unsigned char)texto[tamanho - 1]))
        texto[--tamanho] = '\0';
}

static void separar_comando(char *linha, char **comando, char **argumento){
    char *fim;

    *comando = linha + strspn(linha, " \t");
    fim = *comando + strcspn(*comando, " \t\r\n");
    if (*fim != '\0')
        *fim++ = '\0';
    *argumento = fim + strspn(fim, " \t");
    remover_espacos_finais(*argumento);
}

static void comando_altura(t_binary_tree *arvore, const char *argumento){
    t_binary_tree *no = NULL;
    if(argumento[0] != '\0' && argumento[1] == '\0')
        no = buscar_arvore(arvore, argumento[0]);
    if(no == NULL)
        printf("node not found\n");
    else{
        printf("%d\n", altura_arvore(no));
    }
     
}

static int executar_comando(t_binary_tree **arvore, const char *comando, const char *argumento){
    if(strcmp(comando, "exit") == 0)
        return 0;
    if(strcmp(comando, "create") == 0){
        if (!criar_arvore(argumento, arvore))
            printf("invalido\n");
    } else if(strcmp(comando, "pre") == 0){
        pre_ordem(*arvore);
        printf("\n");
    } else if( strcmp(comando, "in") == 0){
        in_ordem(*arvore);
        printf("\n");
    } else if (strcmp(comando, "post") == 0){
        pos_ordem(*arvore);
        printf("\n");
    } else if(strcmp(comando, "height") == 0){
        comando_altura(*arvore, argumento);
    } else if(strcmp(comando, "print") == 0){
        imprimir_arvore(*arvore);
    } else if(comando[0] != '\0') {
        printf("invalido\n");
    }
    return 1;
}

int main(){
    t_binary_tree *arvore = NULL;
    char linha[65536]; // tamanho linha
    char *comando, *argumento;

    while (fgets(linha, sizeof(linha), stdin) != NULL){
        separar_comando(linha, &comando, &argumento);
        if (!executar_comando(&arvore, comando, argumento))
            break;
    }
    destruir_arvore(arvore);
    return 0;
}