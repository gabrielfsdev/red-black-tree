#include <climits>

#include "../../include/interno/testes_interno.hpp"

int teste_busca() {
    int falhas = 0;
    ArvoreRB arvore;
    rb_inicializar(&arvore);

    tst_conferir(rb_buscar(&arvore, 10) == NULL, "busca em arvore vazia retorna NULL", &falhas);

    tst_preencher(&arvore, 300, PADRAO_EMBARALHADO);
    int todas_encontradas = 1;
    for (int i = 0; i < 300; i++) {
        int chave = tst_chave_padrao(i, 300, PADRAO_EMBARALHADO);
        NoFLA *achado = rb_buscar(&arvore, chave);
        if (achado == NULL || achado->chave != chave) todas_encontradas = 0;
    }
    tst_conferir(todas_encontradas, "todas as chaves inseridas sao encontradas", &falhas);
    tst_conferir(rb_buscar(&arvore, 0) == NULL, "chave ausente (0) retorna NULL", &falhas);
    tst_conferir(rb_buscar(&arvore, -1) == NULL, "chave ausente (-1) retorna NULL", &falhas);
    tst_conferir(rb_buscar(&arvore, INT_MAX) == NULL, "chave ausente (INT_MAX) retorna NULL",
                 &falhas);

    int chave_removida = tst_chave_padrao(0, 300, PADRAO_EMBARALHADO);
    rb_remover(&arvore, chave_removida);
    tst_conferir(rb_buscar(&arvore, chave_removida) == NULL,
                 "chave removida deixa de ser encontrada", &falhas);
    rb_destruir(&arvore);
    return falhas;
}
