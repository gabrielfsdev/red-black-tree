#include <climits>
#include <cstdio>

#include "../../include/interno/testes_interno.hpp"

#define PRIMO_PERMUTACAO 1000003L

const char *tst_nome_padrao(int padrao) {
    if (padrao == PADRAO_CRESCENTE) return "crescente";
    if (padrao == PADRAO_DECRESCENTE) return "decrescente";
    return "embaralhada";
}

void tst_conferir(int condicao, const char *descricao, int *falhas) {
    if (condicao) return;
    printf("    FALHOU: %s\n", descricao);
    (*falhas)++;
}

void tst_conferir_padrao(int condicao, const char *padrao, const char *descricao, int *falhas) {
    if (condicao) return;
    printf("    FALHOU (%s): %s\n", padrao, descricao);
    (*falhas)++;
}

int tst_chave_padrao(int posicao, int total, int padrao) {
    if (padrao == PADRAO_CRESCENTE) return posicao + 1;
    if (padrao == PADRAO_DECRESCENTE) return total - posicao;
    return (int)(((posicao + 1) * 7919L) % PRIMO_PERMUTACAO) + 1;
}

int tst_em_ordem_estrito(const NoFLA *no, long *anterior) {
    if (no == NULL) return 1;
    if (!tst_em_ordem_estrito(no->esq, anterior)) return 0;
    if (no->chave <= *anterior) return 0;
    *anterior = no->chave;
    return tst_em_ordem_estrito(no->dir, anterior);
}

int tst_pais_consistentes(const NoFLA *no, const NoFLA *pai) {
    if (no == NULL) return 1;
    if (no->pai != pai) return 0;
    return tst_pais_consistentes(no->esq, no) && tst_pais_consistentes(no->dir, no);
}

int tst_arvore_integra(const ArvoreRB *arvore) {
    long anterior = LONG_MIN;
    return rb_verificar(arvore).valida && tst_em_ordem_estrito(arvore->raiz, &anterior) &&
           tst_pais_consistentes(arvore->raiz, NULL);
}

int tst_preencher(ArvoreRB *arvore, int total, int padrao) {
    int inseridas = 0;
    for (int i = 0; i < total; i++) {
        if (rb_inserir(arvore, tst_chave_padrao(i, total, padrao)) == 1) inseridas++;
    }
    return inseridas;
}

void tst_ligar(NoFLA *pai, NoFLA *esq, NoFLA *dir) {
    pai->esq = esq;
    pai->dir = dir;
    if (esq != NULL) esq->pai = pai;
    if (dir != NULL) dir->pai = pai;
}
