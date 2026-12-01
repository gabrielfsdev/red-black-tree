#include <ctime>

#include "../../include/interno/exp_interno.hpp"

#define PRIMO_PERMUTACAO 1000003L

double exp_agora_ms() {
    return (double)clock() * 1000.0 / CLOCKS_PER_SEC;
}

int exp_chave_da_posicao(int posicao, int total, OrdemChaves ordem) {
    return ordem == ORDEM_CRESCENTE ? posicao + 1 : total - posicao;
}

int exp_chave_embaralhada(int posicao) {
    return (int)(((posicao + 1) * 7919L) % PRIMO_PERMUTACAO) + 1;
}

const char *exp_nome_ordem(OrdemChaves ordem) {
    return ordem == ORDEM_CRESCENTE ? "crescente" : "decrescente";
}
