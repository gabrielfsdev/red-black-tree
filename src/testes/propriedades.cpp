#include "../../include/interno/testes_interno.hpp"

int teste_propriedades() {
    int falhas = 0;
    ArvoreRB arvore;
    rb_inicializar(&arvore);

    tst_conferir(rb_verificar(&arvore).valida, "arvore vazia e valida", &falhas);

    arvore.raiz = rb_criar_no(10, VERMELHO);
    ResultadoVerificacao resultado = rb_verificar(&arvore);
    tst_conferir(!resultado.prop2_raiz_preta && !resultado.valida, "detecta raiz vermelha",
                 &falhas);
    rb_destruir(&arvore);

    NoFLA *raiz = rb_criar_no(10, PRETO);
    NoFLA *filho_vermelho = rb_criar_no(20, VERMELHO);
    NoFLA *neto_vermelho = rb_criar_no(30, VERMELHO);
    tst_ligar(filho_vermelho, NULL, neto_vermelho);
    tst_ligar(raiz, NULL, filho_vermelho);
    arvore.raiz = raiz;
    resultado = rb_verificar(&arvore);
    tst_conferir(!resultado.prop4_sem_vermelho_duplo && !resultado.valida, "detecta vermelho duplo",
                 &falhas);
    rb_destruir(&arvore);

    raiz = rb_criar_no(10, PRETO);
    tst_ligar(raiz, rb_criar_no(5, PRETO), NULL);
    arvore.raiz = raiz;
    resultado = rb_verificar(&arvore);
    tst_conferir(!resultado.prop5_altura_negra && !resultado.valida,
                 "detecta altura negra diferente", &falhas);
    rb_destruir(&arvore);

    raiz = rb_criar_no(10, PRETO);
    raiz->cor = (Cor)7;
    arvore.raiz = raiz;
    resultado = rb_verificar(&arvore);
    tst_conferir(!resultado.prop1_cores_validas && !resultado.valida, "detecta cor invalida",
                 &falhas);
    rb_destruir(&arvore);

    rb_inicializar(&arvore);
    tst_preencher(&arvore, 2000, PADRAO_EMBARALHADO);
    for (int i = 0; i < 1000; i++) {
        rb_remover(&arvore, tst_chave_padrao(i, 2000, PADRAO_EMBARALHADO));
    }
    tst_conferir(tst_arvore_integra(&arvore), "valida apos 2000 insercoes e 1000 remocoes",
                 &falhas);
    rb_destruir(&arvore);
    return falhas;
}
