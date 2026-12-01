#ifndef MENU_HPP
#define MENU_HPP

#include "rbtree.hpp"

typedef enum OpcaoMenu {
    OPCAO_SAIR = 0,
    OPCAO_INSERIR = 1,
    OPCAO_BUSCAR = 2,
    OPCAO_REMOVER = 3,
    OPCAO_EM_ORDEM = 4,
    OPCAO_EXIBIR_ARVORE = 5,
    OPCAO_MIN_MAX = 6,
    OPCAO_ALTURA_NOS = 7,
    OPCAO_VERIFICAR = 8,
    OPCAO_SALVAR = 9,
    OPCAO_CARREGAR = 10
} OpcaoMenu;

void menu_exibir();                                   /* imprime o menu padronizado */
int menu_ler_inteiro(const char *prompt, int *valor); /* 1 = ok, 0 = entrada invalida/EOF */
void menu_executar(ArvoreRB *arvore, OpcaoMenu opcao);
void menu_loop(ArvoreRB *arvore); /* repete ate a opcao 0; libera a arvore ao sair */

#endif
