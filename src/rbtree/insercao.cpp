#include "../../include/interno/rb_interno.hpp"

static void inserir_corrigir(ArvoreRB *arvore, NoFLA *novo) {
    while (cor(novo->pai) == VERMELHO) {
        NoFLA *pai = novo->pai;
        NoFLA *avo = pai->pai;
        bool pai_a_direita = (pai == avo->dir);
        NoFLA *tio = filho(avo, !pai_a_direita);

        if (cor(tio) == VERMELHO) {
            pai->cor = PRETO;
            tio->cor = PRETO;
            avo->cor = VERMELHO;
            novo = avo;
            continue;
        }

        if (novo == filho(pai, !pai_a_direita)) {
            novo = pai;
            rb_rotacionar(arvore, novo, !pai_a_direita);
            pai = novo->pai;
        }

        pai->cor = PRETO;
        avo->cor = VERMELHO;
        rb_rotacionar(arvore, avo, pai_a_direita);
    }
    arvore->raiz->cor = PRETO;
}

int rb_inserir(ArvoreRB *arvore, int chave) {
    NoFLA *pai = NULL;
    NoFLA *atual = arvore->raiz;
    while (atual != NULL) {
        if (chave == atual->chave) return 0;
        pai = atual;
        atual = chave < atual->chave ? atual->esq : atual->dir;
    }

    NoFLA *novo = rb_criar_no(chave, VERMELHO);
    if (novo == NULL) return -1;
    novo->pai = pai;
    if (pai == NULL) {
        arvore->raiz = novo;
    } else {
        filho(pai, chave > pai->chave) = novo;
    }

    inserir_corrigir(arvore, novo);
    return 1;
}
