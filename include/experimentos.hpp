#ifndef EXPERIMENTOS_HPP
#define EXPERIMENTOS_HPP

typedef enum OrdemChaves { ORDEM_CRESCENTE, ORDEM_DECRESCENTE } OrdemChaves;

typedef struct ResultadoExperimento {
    int n;
    OrdemChaves ordem;

    int altura_rb;
    int altura_abb;

    double tempo_insercao_rb_ms;
    double tempo_busca_rb_ms;
    double tempo_remocao_rb_ms;
    double tempo_insercao_abb_ms;
    double tempo_busca_abb_ms;
    double tempo_remocao_abb_ms;

    long rotacoes;
    double rotacoes_por_insercao;
    int propriedades_ok;
} ResultadoExperimento;

ResultadoExperimento exp_executar(int total, OrdemChaves ordem);

int exp_persistencia(int total, const char *nome_arquivo);

void exp_executar_todos();

#endif
