#include <cstdio>

#include "exp_interno.hpp"

#define ARQUIVO_EXPERIMENTO "experimento_arvore.bin"

ResultadoExperimento exp_executar(int total, OrdemChaves ordem) {
    ResultadoExperimento resultado = {};
    resultado.n = total;
    resultado.ordem = ordem;
    exp_medir_rb(total, ordem, &resultado);
    exp_medir_abb(total, ordem, &resultado);
    return resultado;
}

#define QTD_TAMANHOS 3
#define QTD_ORDENS 2

void exp_executar_todos() {
    const int tamanhos[QTD_TAMANHOS] = {1000, 10000, 100000};
    const OrdemChaves ordens[QTD_ORDENS] = {ORDEM_CRESCENTE, ORDEM_DECRESCENTE};
    ResultadoExperimento resultados[QTD_TAMANHOS * QTD_ORDENS];

    int indice = 0;
    for (int i = 0; i < QTD_TAMANHOS; i++) {
        for (int j = 0; j < QTD_ORDENS; j++) {
            printf("Executando N=%d (%s)...\n", tamanhos[i], exp_nome_ordem(ordens[j]));
            fflush(stdout);
            resultados[indice++] = exp_executar(tamanhos[i], ordens[j]);
        }
    }

    printf("\n== Altura, rotacoes e propriedades ==\n");
    printf("%-8s %-12s %7s %7s %10s %12s %12s\n", "N", "ordem", "h(RB)", "h(ABB)", "rotacoes",
           "rot/insercao", "propriedades");
    for (int i = 0; i < indice; i++) {
        const ResultadoExperimento *resultado = &resultados[i];
        printf("%-8d %-12s %7d %7d %10ld %12.3f %12s\n", resultado->n,
               exp_nome_ordem(resultado->ordem), resultado->altura_rb, resultado->altura_abb,
               resultado->rotacoes, resultado->rotacoes_por_insercao,
               resultado->propriedades_ok ? "OK" : "FALHOU");
    }

    printf("\n== Tempo total em ms (RB / ABB) ==\n");
    printf("%-8s %-12s %20s %20s %20s\n", "N", "ordem", "insercao", "busca", "remocao");
    for (int i = 0; i < indice; i++) {
        const ResultadoExperimento *resultado = &resultados[i];
        printf("%-8d %-12s %9.2f /%9.2f %9.2f /%9.2f %9.2f /%9.2f\n", resultado->n,
               exp_nome_ordem(resultado->ordem), resultado->tempo_insercao_rb_us / 1000.0,
               resultado->tempo_insercao_abb_us / 1000.0, resultado->tempo_busca_rb_us / 1000.0,
               resultado->tempo_busca_abb_us / 1000.0, resultado->tempo_remocao_rb_us / 1000.0,
               resultado->tempo_remocao_abb_us / 1000.0);
    }

    printf("\n== Persistencia (salvar e carregar) ==\n");
    for (int i = 0; i < QTD_TAMANHOS; i++) {
        int identica = exp_persistencia(tamanhos[i], ARQUIVO_EXPERIMENTO);
        printf("N=%-8d %s\n", tamanhos[i], identica ? "arvore identica" : "FALHOU");
    }
    remove(ARQUIVO_EXPERIMENTO);
}
