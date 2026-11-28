#ifndef PERSISTENCIA_HPP
#define PERSISTENCIA_HPP

#include "rbtree.hpp"

/*
 * Formato binario (pre-ordem):
 *   no vazio : int chave = -1
 *   no       : int chave, int cor (0 = VERMELHO, 1 = PRETO)
 * Ao carregar, os ponteiros para o pai sao recalculados.
 *
 * Obs.: -1 e reservado como marcador de NULL, portanto nao pode
 * ser usado como chave valida.
 */

#define MARCADOR_NULL (-1)

/* Retornos: 1 = sucesso, 0 = falha (arquivo/formato/memoria). */
int rb_salvar(const ArvoreRB *t, const char *nome_arquivo);

/* Substitui o conteudo de t; em caso de falha, t permanece inalterada. */
int rb_carregar(ArvoreRB *t, const char *nome_arquivo);

#endif 
