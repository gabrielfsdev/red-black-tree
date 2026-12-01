#include "../../include/interno/testes_interno.hpp"

#define LIMITE_ALTURA_1000 20 /* 2 * log2(1001), arredondado para baixo */

int teste_min_max_altura_contagem() {
    int falhas = 0;
    ArvoreRB arvore;
    rb_inicializar(&arvore);

    tst_conferir(rb_minimo(arvore.raiz) == NULL, "minimo de arvore vazia e NULL", &falhas);
    tst_conferir(rb_maximo(arvore.raiz) == NULL, "maximo de arvore vazia e NULL", &falhas);
    tst_conferir(rb_altura(arvore.raiz) == 0, "altura de arvore vazia e 0", &falhas);
    tst_conferir(rb_contar_nos(arvore.raiz) == 0, "contagem de arvore vazia e 0", &falhas);

    const int perfeita[7] = {4, 2, 6, 1, 3, 5, 7};
    for (int i = 0; i < 7; i++) {
        rb_inserir(&arvore, perfeita[i]);
    }
    tst_conferir(rb_minimo(arvore.raiz)->chave == 1, "minimo e 1", &falhas);
    tst_conferir(rb_maximo(arvore.raiz)->chave == 7, "maximo e 7", &falhas);
    tst_conferir(rb_altura(arvore.raiz) == 3, "altura de 7 nos balanceados e 3", &falhas);
    tst_conferir(rb_contar_nos(arvore.raiz) == 7, "contagem e 7", &falhas);
    rb_destruir(&arvore);

    rb_inicializar(&arvore);
    tst_preencher(&arvore, 1000, PADRAO_CRESCENTE);
    tst_conferir(rb_contar_nos(arvore.raiz) == 1000, "1000 chaves crescentes: contagem", &falhas);
    tst_conferir(rb_altura(arvore.raiz) <= LIMITE_ALTURA_1000,
                 "1000 chaves crescentes: altura dentro de 2*log2(n+1)", &falhas);
    tst_conferir(rb_minimo(arvore.raiz)->chave == 1 && rb_maximo(arvore.raiz)->chave == 1000,
                 "1000 chaves crescentes: minimo e maximo", &falhas);
    rb_destruir(&arvore);
    return falhas;
}
