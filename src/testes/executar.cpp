#include <cstdio>

#include "../../include/interno/testes_interno.hpp"

typedef struct CasoTeste {
    const char *nome;
    int (*executar)();
} CasoTeste;

int testes_executar_todos() {
    const CasoTeste casos[] = {
        {"insercao", teste_insercao},
        {"busca", teste_busca},
        {"remocao", teste_remocao},
        {"rotacoes", teste_rotacoes},
        {"min/max/altura/contagem", teste_min_max_altura_contagem},
        {"propriedades", teste_propriedades},
        {"persistencia", teste_persistencia},
    };
    const int quantidade = (int)(sizeof casos / sizeof casos[0]);

    int total_falhas = 0;
    for (int i = 0; i < quantidade; i++) {
        printf("[teste] %s\n", casos[i].nome);
        int falhas = casos[i].executar();
        printf("[%s] %s\n", falhas == 0 ? "ok" : "falhou", casos[i].nome);
        total_falhas += falhas;
    }

    if (total_falhas == 0) {
        printf("\nTodos os testes passaram.\n");
    } else {
        printf("\n%d verificacao(oes) falharam.\n", total_falhas);
    }
    return total_falhas;
}
