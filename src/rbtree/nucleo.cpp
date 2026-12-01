#include <cstdlib>

#include "../../include/interno/rb_interno.hpp"

void rb_inicializar(ArvoreRB *arvore) {
    arvore->raiz = NULL;
    arvore->rotacoes = 0;
}

static void liberar_subarvore(NoFLA *no) {
    if (no == NULL) return;
    liberar_subarvore(no->esq);
    liberar_subarvore(no->dir);
    free(no);
}

void rb_destruir(ArvoreRB *arvore) {
    liberar_subarvore(arvore->raiz);
    rb_inicializar(arvore);
}

NoFLA *rb_criar_no(int chave, Cor cor) {
    NoFLA *no = (NoFLA *)malloc(sizeof(NoFLA));
    if (no == NULL) return NULL;
    no->chave = chave;
    no->cor = cor;
    no->esq = no->dir = no->pai = NULL;
    return no;
}

void rb_trocar_filho(ArvoreRB *arvore, NoFLA *pai, NoFLA *antigo, NoFLA *novo) {
    if (pai == NULL) {
        arvore->raiz = novo;
    } else if (pai->esq == antigo) {
        pai->esq = novo;
    } else {
        pai->dir = novo;
    }
}

void rb_rotacionar(ArvoreRB *arvore, NoFLA *no, bool para_esquerda) {
    bool sobe_direito = para_esquerda;
    NoFLA *sobe = filho(no, sobe_direito);
    NoFLA *meio = filho(sobe, !sobe_direito);
    filho(no, sobe_direito) = meio;
    if (meio != NULL) meio->pai = no;

    sobe->pai = no->pai;
    rb_trocar_filho(arvore, no->pai, no, sobe);

    filho(sobe, !sobe_direito) = no;
    no->pai = sobe;
    arvore->rotacoes++;
}

void rb_rotacao_esquerda(ArvoreRB *arvore, NoFLA *no) {
    rb_rotacionar(arvore, no, true);
}

void rb_rotacao_direita(ArvoreRB *arvore, NoFLA *no) {
    rb_rotacionar(arvore, no, false);
}
