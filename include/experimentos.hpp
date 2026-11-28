#ifndef EXPERIMENTOS_HPP
#define EXPERIMENTOS_HPP

typedef enum OrdemChaves {
    ORDEM_CRESCENTE,
    ORDEM_DECRESCENTE
} OrdemChaves;

typedef struct ResultadoExperimento {
    int n;
    OrdemChaves ordem;

    int altura_rb;
    int altura_abb;

    double tempo_insercao_rb_us;   /* tempo total em microssegundos */
    double tempo_busca_rb_us;
    double tempo_remocao_rb_us;
    double tempo_insercao_abb_us;
    double tempo_busca_abb_us;
    double tempo_remocao_abb_us;

    long   rotacoes;
    double rotacoes_por_insercao;  /* media */
    int    propriedades_ok;        /* 1 se rb_verificar() valida apos as operacoes */
} ResultadoExperimento;

/* Experimentos 1-4: altura, tempo, rotacoes e verificacao para um dado N e ordem. */
ResultadoExperimento exp_executar(int n, OrdemChaves ordem);

/* Experimento 5: salva/carrega arvore com n nos e compara (em-ordem, altura, cores). 1 = identica. */
int exp_persistencia(int n, const char *nome_arquivo);

/* Roda N = 10^3, 10^4, 10^5 em ambas as ordens e imprime tabelas. */
void exp_executar_todos(void);

#endif 
