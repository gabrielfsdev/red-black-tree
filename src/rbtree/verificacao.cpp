#include "../../include/interno/rb_interno.hpp"

static int verificar(const NoFLA *no, ResultadoVerificacao *resultado) {
    if (no == NULL) return 1;
    if (no->cor != VERMELHO && no->cor != PRETO) resultado->prop1_cores_validas = 0;
    if (no->cor == VERMELHO && (cor(no->esq) == VERMELHO || cor(no->dir) == VERMELHO)) {
        resultado->prop4_sem_vermelho_duplo = 0;
    }

    int he = verificar(no->esq, resultado);
    int hd = verificar(no->dir, resultado);
    if (he < 0 || hd < 0 || he != hd) {
        resultado->prop5_altura_negra = 0;
        return -1;
    }
    return he + (no->cor == PRETO ? 1 : 0);
}

ResultadoVerificacao rb_verificar(const ArvoreRB *arvore) {
    ResultadoVerificacao resultado;
    resultado.prop1_cores_validas = 1;
    resultado.prop2_raiz_preta = (arvore->raiz == NULL || arvore->raiz->cor == PRETO);
    resultado.prop3_folhas_pretas = 1;
    resultado.prop4_sem_vermelho_duplo = 1;
    resultado.prop5_altura_negra = 1;
    verificar(arvore->raiz, &resultado);
    resultado.valida = resultado.prop1_cores_validas && resultado.prop2_raiz_preta &&
                       resultado.prop3_folhas_pretas && resultado.prop4_sem_vermelho_duplo &&
                       resultado.prop5_altura_negra;
    return resultado;
}
