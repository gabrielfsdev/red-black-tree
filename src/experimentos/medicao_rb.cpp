#include "exp_interno.hpp"
#include "../../include/rbtree.hpp"

void exp_medir_rb(int total, OrdemChaves ordem, ResultadoExperimento *resultado) {
    ArvoreRB arvore;
    rb_inicializar(&arvore);
    int ok = 1;

    double inicio = exp_agora_us();
    for (int i = 0; i < total; i++) {
        rb_inserir(&arvore, exp_chave_da_posicao(i, total, ordem));
    }
    resultado->tempo_insercao_rb_us = exp_agora_us() - inicio;
    resultado->altura_rb = rb_altura(arvore.raiz);
    resultado->rotacoes = arvore.rotacoes;
    resultado->rotacoes_por_insercao = total > 0 ? (double)arvore.rotacoes / total : 0.0;
    if (!rb_verificar(&arvore).valida) ok = 0;

    inicio = exp_agora_us();
    for (int i = 0; i < total; i++) {
        if (rb_buscar(&arvore, exp_chave_da_posicao(i, total, ordem)) == NULL) ok = 0;
    }
    resultado->tempo_busca_rb_us = exp_agora_us() - inicio;

    int metade = total / 2;
    double tempo_remocao = 0.0;
    inicio = exp_agora_us();
    for (int i = 0; i < metade; i++) {
        if (!rb_remover(&arvore, exp_chave_da_posicao(i, total, ordem))) ok = 0;
    }
    tempo_remocao += exp_agora_us() - inicio;
    if (!rb_verificar(&arvore).valida) ok = 0;

    inicio = exp_agora_us();
    for (int i = metade; i < total; i++) {
        if (!rb_remover(&arvore, exp_chave_da_posicao(i, total, ordem))) ok = 0;
    }
    tempo_remocao += exp_agora_us() - inicio;
    if (!rb_verificar(&arvore).valida || arvore.raiz != NULL) ok = 0;

    resultado->tempo_remocao_rb_us = tempo_remocao;
    resultado->propriedades_ok = ok;
    rb_destruir(&arvore);
}
