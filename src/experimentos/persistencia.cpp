#include "../../include/interno/exp_interno.hpp"
#include "../../include/persistencia.hpp"
#include "../../include/rbtree.hpp"

static int arvores_iguais(const NoFLA *primeira, const NoFLA *segunda) {
    if (primeira == NULL || segunda == NULL) return primeira == segunda;
    if (primeira->chave != segunda->chave || primeira->cor != segunda->cor) return 0;
    return arvores_iguais(primeira->esq, segunda->esq) &&
           arvores_iguais(primeira->dir, segunda->dir);
}

int exp_persistencia(int total, const char *nome_arquivo) {
    ArvoreRB original;
    rb_inicializar(&original);
    for (int i = 0; i < total; i++) {
        rb_inserir(&original, exp_chave_embaralhada(i));
    }

    ArvoreRB carregada;
    rb_inicializar(&carregada);
    int identica = rb_salvar(&original, nome_arquivo) && rb_carregar(&carregada, nome_arquivo) &&
                   arvores_iguais(original.raiz, carregada.raiz) &&
                   rb_altura(original.raiz) == rb_altura(carregada.raiz) &&
                   rb_contar_nos(original.raiz) == rb_contar_nos(carregada.raiz);

    rb_destruir(&original);
    rb_destruir(&carregada);
    return identica;
}
