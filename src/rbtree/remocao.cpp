#include <cstdlib>

#include "rb_interno.hpp"

static void transplantar(ArvoreRB *t, NoFLA *u, NoFLA *v) {
    rb_trocar_filho(t, u->pai, u, v);
    if (v != NULL) v->pai = u->pai;
}

static void remover_corrigir(ArvoreRB *t, NoFLA *x, NoFLA *pai) {
    while (x != t->raiz && cor(x) == PRETO) {
        bool x_a_direita = (x == pai->dir);
        NoFLA *w = filho(pai, !x_a_direita);

        if (cor(w) == VERMELHO) {
            w->cor = PRETO;
            pai->cor = VERMELHO;
            rb_rotacionar(t, pai, !x_a_direita);
            w = filho(pai, !x_a_direita);
        }

        if (cor(w->esq) == PRETO && cor(w->dir) == PRETO) {
            w->cor = VERMELHO;
            x = pai;
            pai = x->pai;
            continue;
        }

        if (cor(filho(w, !x_a_direita)) == PRETO) {
            filho(w, x_a_direita)->cor = PRETO;
            w->cor = VERMELHO;
            rb_rotacionar(t, w, x_a_direita);
            w = filho(pai, !x_a_direita);
        }

        w->cor = pai->cor;
        pai->cor = PRETO;
        filho(w, !x_a_direita)->cor = PRETO;
        rb_rotacionar(t, pai, !x_a_direita);
        x = t->raiz;
    }
    if (x != NULL) x->cor = PRETO;
}

int rb_remover(ArvoreRB *t, int chave) {
    NoFLA *z = rb_buscar(t, chave);
    if (z == NULL) return 0;

    Cor cor_removida = z->cor;
    NoFLA *x;
    NoFLA *pai_x;

    if (z->esq == NULL || z->dir == NULL) {
        x = (z->esq != NULL) ? z->esq : z->dir;
        pai_x = z->pai;
        transplantar(t, z, x);
    } else {
        NoFLA *y = rb_minimo(z->dir);
        cor_removida = y->cor;
        x = y->dir;
        if (y->pai == z) {
            pai_x = y;
        } else {
            pai_x = y->pai;
            transplantar(t, y, x);
            y->dir = z->dir;
            y->dir->pai = y;
        }
        transplantar(t, z, y);
        y->esq = z->esq;
        y->esq->pai = y;
        y->cor = z->cor;
    }
    free(z);

    if (cor_removida == PRETO) remover_corrigir(t, x, pai_x);
    return 1;
}
