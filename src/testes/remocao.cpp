#include <cstdio>

#include "../../include/interno/testes_interno.hpp"

static int posicao_remocao(int ordem, int total, int padrao) {
    if (padrao == PADRAO_CRESCENTE) return ordem;
    if (padrao == PADRAO_DECRESCENTE) return total - 1 - ordem;
    return (int)((ordem * 7919L) % total);
}

static void ciclo_remocao(int total, int padrao_insercao, int padrao_remocao, int *falhas) {
    ArvoreRB arvore;
    rb_inicializar(&arvore);
    tst_preencher(&arvore, total, padrao_insercao);

    int removeu_todas = 1;
    int sempre_integra = 1;
    int sempre_ausente = 1;
    int contagem_certa = 1;
    for (int i = 0; i < total; i++) {
        int chave =
            tst_chave_padrao(posicao_remocao(i, total, padrao_remocao), total, padrao_insercao);
        if (rb_remover(&arvore, chave) != 1) removeu_todas = 0;
        if (!tst_arvore_integra(&arvore)) sempre_integra = 0;
        if (rb_buscar(&arvore, chave) != NULL) sempre_ausente = 0;
        if (rb_contar_nos(arvore.raiz) != total - i - 1) contagem_certa = 0;
    }

    char descricao[80];
    snprintf(descricao, sizeof descricao, "inserir %s e remover %s",
             tst_nome_padrao(padrao_insercao), tst_nome_padrao(padrao_remocao));
    tst_conferir_padrao(removeu_todas, descricao, "todas as remocoes retornam 1", falhas);
    tst_conferir_padrao(sempre_integra, descricao, "arvore integra apos cada remocao", falhas);
    tst_conferir_padrao(sempre_ausente, descricao, "chave removida nao e mais encontrada", falhas);
    tst_conferir_padrao(contagem_certa, descricao, "contagem de nos diminui em 1", falhas);
    tst_conferir_padrao(arvore.raiz == NULL, descricao, "arvore termina vazia", falhas);
    rb_destruir(&arvore);
}

int teste_remocao() {
    int falhas = 0;
    ArvoreRB arvore;
    rb_inicializar(&arvore);

    tst_conferir(rb_remover(&arvore, 1) == 0, "remover de arvore vazia retorna 0", &falhas);
    rb_inserir(&arvore, 10);
    tst_conferir(rb_remover(&arvore, 99) == 0, "remover chave inexistente retorna 0", &falhas);
    tst_conferir(rb_remover(&arvore, 10) == 1, "remover a unica chave retorna 1", &falhas);
    tst_conferir(arvore.raiz == NULL, "arvore fica vazia", &falhas);
    rb_destruir(&arvore);

    for (int insercao = 0; insercao < QTD_PADROES; insercao++) {
        for (int remocao = 0; remocao < QTD_PADROES; remocao++) {
            ciclo_remocao(200, insercao, remocao, &falhas);
        }
    }
    return falhas;
}
