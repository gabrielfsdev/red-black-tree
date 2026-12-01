#include "../../include/interno/testes_interno.hpp"

int teste_insercao() {
    int falhas = 0;
    ArvoreRB arvore;
    rb_inicializar(&arvore);

    tst_conferir(rb_inserir(&arvore, 50) == 1, "inserir em arvore vazia retorna 1", &falhas);
    tst_conferir(arvore.raiz != NULL && arvore.raiz->cor == PRETO, "a raiz fica preta", &falhas);
    tst_conferir(arvore.raiz != NULL && arvore.raiz->pai == NULL, "a raiz nao tem pai", &falhas);
    tst_conferir(rb_inserir(&arvore, 50) == 0, "chave repetida retorna 0", &falhas);
    tst_conferir(rb_contar_nos(arvore.raiz) == 1, "chave repetida nao cria no", &falhas);
    rb_destruir(&arvore);

    for (int padrao = 0; padrao < QTD_PADROES; padrao++) {
        rb_inicializar(&arvore);
        int validas = 1;
        int inseridas = 0;
        for (int i = 0; i < 500; i++) {
            if (rb_inserir(&arvore, tst_chave_padrao(i, 500, padrao)) == 1) inseridas++;
            if (!tst_arvore_integra(&arvore)) validas = 0;
        }
        tst_conferir_padrao(validas, tst_nome_padrao(padrao), "arvore integra apos cada insercao",
                            &falhas);
        tst_conferir_padrao(inseridas == 500, tst_nome_padrao(padrao), "todas as chaves inseridas",
                            &falhas);
        tst_conferir_padrao(rb_contar_nos(arvore.raiz) == inseridas, tst_nome_padrao(padrao),
                            "contagem de nos igual ao numero de insercoes", &falhas);
        rb_destruir(&arvore);
    }
    return falhas;
}
