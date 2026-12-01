#include <cstdlib>

#include "rb_interno.hpp"

void rb_inicializar(ArvoreRB *t) {
    t->raiz = NULL;
    t->rotacoes = 0;
}

static void liberar_subarvore(NoFLA *n) {
    if (n == NULL) return;
    liberar_subarvore(n->esq);
    liberar_subarvore(n->dir);
    free(n);
}

void rb_destruir(ArvoreRB *t) {
    liberar_subarvore(t->raiz);
    rb_inicializar(t);
}

NoFLA *rb_criar_no(int chave, Cor cor) {
    NoFLA *n = (NoFLA *)malloc(sizeof(NoFLA));
    if (n == NULL) return NULL;
    n->chave = chave;
    n->cor = cor;
    n->esq = n->dir = n->pai = NULL;
    return n;
}

void rb_trocar_filho(ArvoreRB *t, NoFLA *pai, NoFLA *antigo, NoFLA *novo) {
    if (pai == NULL)
        t->raiz = novo;
    else if (pai->esq == antigo)
        pai->esq = novo;
    else
        pai->dir = novo;
}

void rb_rotacionar(ArvoreRB *t, NoFLA *no, bool para_esquerda) {
    bool sobe_direito = para_esquerda;
    NoFLA *sobe = filho(no, sobe_direito);
    NoFLA *meio = filho(sobe, !sobe_direito);
    filho(no, sobe_direito) = meio;
    if (meio != NULL) meio->pai = no;

    sobe->pai = no->pai;
    rb_trocar_filho(t, no->pai, no, sobe);

    filho(sobe, !sobe_direito) = no;
    no->pai = sobe;
    t->rotacoes++;
}

void rb_rotacao_esquerda(ArvoreRB *t, NoFLA *x) {
    rb_rotacionar(t, x, true);
}

void rb_rotacao_direita(ArvoreRB *t, NoFLA *y) {
    rb_rotacionar(t, y, false);
}
