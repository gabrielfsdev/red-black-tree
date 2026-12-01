#include "../../include/interno/exp_interno.hpp"
#include "../../include/abb.hpp"

void exp_medir_abb(int total, OrdemChaves ordem, ResultadoExperimento *resultado) {
    ABB arvore;
    abb_inicializar(&arvore);

    double inicio = exp_agora_ms();
    for (int i = 0; i < total; i++) {
        abb_inserir(&arvore, exp_chave_da_posicao(i, total, ordem));
    }
    resultado->tempo_insercao_abb_ms = exp_agora_ms() - inicio;
    resultado->altura_abb = abb_altura(arvore.raiz);

    inicio = exp_agora_ms();
    for (int i = 0; i < total; i++) {
        abb_buscar(&arvore, exp_chave_da_posicao(i, total, ordem));
    }
    resultado->tempo_busca_abb_ms = exp_agora_ms() - inicio;

    inicio = exp_agora_ms();
    for (int i = 0; i < total; i++) {
        abb_remover(&arvore, exp_chave_da_posicao(i, total, ordem));
    }
    resultado->tempo_remocao_abb_ms = exp_agora_ms() - inicio;
    abb_destruir(&arvore);
}
