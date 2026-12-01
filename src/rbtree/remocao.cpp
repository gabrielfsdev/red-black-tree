#include <cstdlib>

#include "../../include/interno/rb_interno.hpp"

static void transplantar(ArvoreRB *arvore, NoFLA *antigo, NoFLA *novo) {
    rb_trocar_filho(arvore, antigo->pai, antigo, novo);
    if (novo != NULL) novo->pai = antigo->pai;
}

static void remover_corrigir(ArvoreRB *arvore, NoFLA *atual, NoFLA *pai) {
    while (atual != arvore->raiz && cor(atual) == PRETO) {
        bool atual_a_direita = (atual == pai->dir);
        NoFLA *irmao = filho(pai, !atual_a_direita);

        if (cor(irmao) == VERMELHO) {
            irmao->cor = PRETO;
            pai->cor = VERMELHO;
            rb_rotacionar(arvore, pai, !atual_a_direita);
            irmao = filho(pai, !atual_a_direita);
        }

        if (cor(irmao->esq) == PRETO && cor(irmao->dir) == PRETO) {
            irmao->cor = VERMELHO;
            atual = pai;
            pai = atual->pai;
            continue;
        }

        if (cor(filho(irmao, !atual_a_direita)) == PRETO) {
            filho(irmao, atual_a_direita)->cor = PRETO;
            irmao->cor = VERMELHO;
            rb_rotacionar(arvore, irmao, atual_a_direita);
            irmao = filho(pai, !atual_a_direita);
        }

        irmao->cor = pai->cor;
        pai->cor = PRETO;
        filho(irmao, !atual_a_direita)->cor = PRETO;
        rb_rotacionar(arvore, pai, !atual_a_direita);
        atual = arvore->raiz;
    }
    if (atual != NULL) atual->cor = PRETO;
}

int rb_remover(ArvoreRB *arvore, int chave) {
    NoFLA *alvo = rb_buscar(arvore, chave);
    if (alvo == NULL) return 0;

    Cor cor_removida = alvo->cor;
    NoFLA *substituto;
    NoFLA *pai_substituto;

    if (alvo->esq == NULL || alvo->dir == NULL) {
        substituto = (alvo->esq != NULL) ? alvo->esq : alvo->dir;
        pai_substituto = alvo->pai;
        transplantar(arvore, alvo, substituto);
    } else {
        NoFLA *sucessor = rb_minimo(alvo->dir);
        cor_removida = sucessor->cor;
        substituto = sucessor->dir;
        if (sucessor->pai == alvo) {
            pai_substituto = sucessor;
        } else {
            pai_substituto = sucessor->pai;
            transplantar(arvore, sucessor, substituto);
            sucessor->dir = alvo->dir;
            sucessor->dir->pai = sucessor;
        }
        transplantar(arvore, alvo, sucessor);
        sucessor->esq = alvo->esq;
        sucessor->esq->pai = sucessor;
        sucessor->cor = alvo->cor;
    }
    free(alvo);

    if (cor_removida == PRETO) remover_corrigir(arvore, substituto, pai_substituto);
    return 1;
}
