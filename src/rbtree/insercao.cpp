#include "rb_interno.hpp"

static void inserir_corrigir(ArvoreRB *t, NoFLA *z) {
    while (cor(z->pai) == VERMELHO) {
        NoFLA *pai = z->pai;
        NoFLA *avo = pai->pai;
        bool pai_a_direita = (pai == avo->dir);
        NoFLA *tio = filho(avo, !pai_a_direita);

        if (cor(tio) == VERMELHO) {
            pai->cor = PRETO;
            tio->cor = PRETO;
            avo->cor = VERMELHO;
            z = avo;
            continue;
        }

        if (z == filho(pai, !pai_a_direita)) {
            z = pai;
            rb_rotacionar(t, z, !pai_a_direita);
            pai = z->pai;
        }

        pai->cor = PRETO;
        avo->cor = VERMELHO;
        rb_rotacionar(t, avo, pai_a_direita);
    }
    t->raiz->cor = PRETO;
}

int rb_inserir(ArvoreRB *t, int chave) {
    NoFLA *pai = NULL;
    NoFLA *atual = t->raiz;
    while (atual != NULL) {
        if (chave == atual->chave) return 0;
        pai = atual;
        atual = chave < atual->chave ? atual->esq : atual->dir;
    }

    NoFLA *z = rb_criar_no(chave, VERMELHO);
    if (z == NULL) return -1;
    z->pai = pai;
    if (pai == NULL)
        t->raiz = z;
    else
        filho(pai, chave > pai->chave) = z;

    inserir_corrigir(t, z);
    return 1;
}
