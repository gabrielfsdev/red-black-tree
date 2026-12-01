#include "rb_interno.hpp"

static int verificar_rec(const NoFLA *n, ResultadoVerificacao *r) {
    if (n == NULL) return 1;
    if (n->cor != VERMELHO && n->cor != PRETO) r->prop1_cores_validas = 0;
    if (n->cor == VERMELHO && (cor(n->esq) == VERMELHO || cor(n->dir) == VERMELHO))
        r->prop4_sem_vermelho_duplo = 0;

    int he = verificar_rec(n->esq, r);
    int hd = verificar_rec(n->dir, r);
    if (he < 0 || hd < 0 || he != hd) {
        r->prop5_altura_negra = 0;
        return -1;
    }
    return he + (n->cor == PRETO ? 1 : 0);
}

ResultadoVerificacao rb_verificar(const ArvoreRB *t) {
    ResultadoVerificacao r;
    r.prop1_cores_validas = 1;
    r.prop2_raiz_preta = (t->raiz == NULL || t->raiz->cor == PRETO);
    r.prop3_folhas_pretas = 1;
    r.prop4_sem_vermelho_duplo = 1;
    r.prop5_altura_negra = 1;
    verificar_rec(t->raiz, &r);
    r.valida = r.prop1_cores_validas && r.prop2_raiz_preta && r.prop3_folhas_pretas &&
               r.prop4_sem_vermelho_duplo && r.prop5_altura_negra;
    return r;
}
