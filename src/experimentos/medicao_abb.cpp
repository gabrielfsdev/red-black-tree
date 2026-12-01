#include "exp_interno.hpp"
#include "../../include/abb.hpp"

void exp_medir_abb(int total, OrdemChaves ordem, ResultadoExperimento *resultado) {
    ABB arvore;
    abb_inicializar(&arvore);

    double inicio = exp_agora_us();
    for (int i = 0; i < total; i++) {
        abb_inserir(&arvore, exp_chave_da_posicao(i, total, ordem));
    }
    resultado->tempo_insercao_abb_us = exp_agora_us() - inicio;
    resultado->altura_abb = abb_altura(arvore.raiz);

    inicio = exp_agora_us();
    for (int i = 0; i < total; i++) {
        abb_buscar(&arvore, exp_chave_da_posicao(i, total, ordem));
    }
    resultado->tempo_busca_abb_us = exp_agora_us() - inicio;

    inicio = exp_agora_us();
    for (int i = 0; i < total; i++) {
        abb_remover(&arvore, exp_chave_da_posicao(i, total, ordem));
    }
    resultado->tempo_remocao_abb_us = exp_agora_us() - inicio;
    abb_destruir(&arvore);
}
