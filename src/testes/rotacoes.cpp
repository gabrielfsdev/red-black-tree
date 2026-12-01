#include <climits>

#include "../../include/interno/testes_interno.hpp"

int teste_rotacoes() {
    int falhas = 0;

    ArvoreRB arvore;
    rb_inicializar(&arvore);
    NoFLA *no_10 = rb_criar_no(10, PRETO);
    NoFLA *no_20 = rb_criar_no(20, PRETO);
    NoFLA *no_30 = rb_criar_no(30, PRETO);
    NoFLA *no_15 = rb_criar_no(15, PRETO);
    tst_ligar(no_10, NULL, no_20);
    tst_ligar(no_20, no_15, no_30);
    arvore.raiz = no_10;

    rb_rotacao_esquerda(&arvore, no_10);
    tst_conferir(arvore.raiz == no_20, "esquerda: o filho direito vira raiz", &falhas);
    tst_conferir(no_20->esq == no_10 && no_20->dir == no_30, "esquerda: no_20 tem 10 e 30",
                 &falhas);
    tst_conferir(no_10->dir == no_15 && no_15->pai == no_10,
                 "esquerda: subarvore do meio muda de pai", &falhas);
    tst_conferir(no_20->pai == NULL && no_10->pai == no_20, "esquerda: ponteiros para o pai",
                 &falhas);
    tst_conferir(arvore.rotacoes == 1, "esquerda: conta uma rotacao", &falhas);
    long anterior = LONG_MIN;
    tst_conferir(tst_em_ordem_estrito(arvore.raiz, &anterior) &&
                     tst_pais_consistentes(arvore.raiz, NULL),
                 "esquerda: ordem BST e ponteiros pai preservados", &falhas);

    rb_rotacao_direita(&arvore, no_20);
    tst_conferir(arvore.raiz == no_10 && no_10->dir == no_20, "direita: desfaz a rotacao", &falhas);
    tst_conferir(no_20->esq == no_15 && no_15->pai == no_20, "direita: 15 volta para o 20",
                 &falhas);
    tst_conferir(arvore.rotacoes == 2, "direita: conta mais uma rotacao", &falhas);
    rb_destruir(&arvore);

    rb_inicializar(&arvore);
    rb_inserir(&arvore, 30);
    rb_inserir(&arvore, 20);
    rb_inserir(&arvore, 10);
    tst_conferir(arvore.rotacoes == 1, "linha: uma rotacao", &falhas);
    tst_conferir(arvore.raiz->chave == 20 && arvore.raiz->cor == PRETO, "linha: 20 vira raiz preta",
                 &falhas);
    tst_conferir(arvore.raiz->esq->cor == VERMELHO && arvore.raiz->dir->cor == VERMELHO,
                 "linha: 10 e 30 vermelhos", &falhas);
    rb_destruir(&arvore);

    rb_inicializar(&arvore);
    rb_inserir(&arvore, 30);
    rb_inserir(&arvore, 10);
    rb_inserir(&arvore, 20);
    tst_conferir(arvore.rotacoes == 2, "triangulo: duas rotacoes", &falhas);
    tst_conferir(arvore.raiz->chave == 20 && arvore.raiz->cor == PRETO,
                 "triangulo: 20 vira raiz preta", &falhas);
    rb_destruir(&arvore);

    rb_inicializar(&arvore);
    rb_inserir(&arvore, 10);
    rb_inserir(&arvore, 5);
    rb_inserir(&arvore, 20);
    rb_inserir(&arvore, 15);
    tst_conferir(arvore.rotacoes == 0, "tio vermelho: nenhuma rotacao", &falhas);
    tst_conferir(arvore.raiz->esq->cor == PRETO && arvore.raiz->dir->cor == PRETO,
                 "tio vermelho: pai e tio ficam pretos", &falhas);
    rb_destruir(&arvore);
    return falhas;
}
