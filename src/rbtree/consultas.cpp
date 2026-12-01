#include <cstdio>

#include "../../include/interno/rb_interno.hpp"

NoFLA *rb_buscar(const ArvoreRB *arvore, int chave) {
    NoFLA *no = arvore->raiz;
    while (no != NULL && no->chave != chave) {
        no = chave < no->chave ? no->esq : no->dir;
    }
    return no;
}

NoFLA *rb_minimo(const NoFLA *no) {
    if (no == NULL) return NULL;
    while (no->esq != NULL) {
        no = no->esq;
    }
    return (NoFLA *)no;
}

NoFLA *rb_maximo(const NoFLA *no) {
    if (no == NULL) return NULL;
    while (no->dir != NULL) {
        no = no->dir;
    }
    return (NoFLA *)no;
}

int rb_altura(const NoFLA *no) {
    if (no == NULL) return 0;
    int he = rb_altura(no->esq);
    int hd = rb_altura(no->dir);
    return 1 + (he > hd ? he : hd);
}

int rb_contar_nos(const NoFLA *no) {
    if (no == NULL) return 0;
    return 1 + rb_contar_nos(no->esq) + rb_contar_nos(no->dir);
}

void rb_em_ordem(const NoFLA *no) {
    if (no == NULL) return;
    rb_em_ordem(no->esq);
    printf("%d ", no->chave);
    rb_em_ordem(no->dir);
}

void rb_imprimir_indentado(const NoFLA *no, int nivel) {
    if (no == NULL) return;
    rb_imprimir_indentado(no->dir, nivel + 1);
    for (int i = 0; i < nivel; i++) {
        printf("    ");
    }
    printf("%d[%c]\n", no->chave, no->cor == PRETO ? 'P' : 'V');
    rb_imprimir_indentado(no->esq, nivel + 1);
}
