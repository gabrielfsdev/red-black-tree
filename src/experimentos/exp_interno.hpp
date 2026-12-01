#ifndef EXP_INTERNO_HPP
#define EXP_INTERNO_HPP

#include <cstddef>

#include "../../include/experimentos.hpp"

double exp_agora_ms();
int exp_chave_da_posicao(int posicao, int total, OrdemChaves ordem);
int exp_chave_embaralhada(int posicao);
const char *exp_nome_ordem(OrdemChaves ordem);
void exp_medir_rb(int total, OrdemChaves ordem, ResultadoExperimento *resultado);
void exp_medir_abb(int total, OrdemChaves ordem, ResultadoExperimento *resultado);

#endif
