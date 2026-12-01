#ifndef TESTES_INTERNO_HPP
#define TESTES_INTERNO_HPP

#include <cstddef>

#include "../../include/rbtree.hpp"
#include "../../include/testes.hpp"

#define QTD_PADROES 3

enum PadraoChaves { PADRAO_CRESCENTE, PADRAO_DECRESCENTE, PADRAO_EMBARALHADO };

void tst_conferir(int condicao, const char *descricao, int *falhas);
void tst_conferir_padrao(int condicao, const char *padrao, const char *descricao, int *falhas);
const char *tst_nome_padrao(int padrao);
int tst_chave_padrao(int posicao, int total, int padrao);
int tst_em_ordem_estrito(const NoFLA *no, long *anterior);
int tst_pais_consistentes(const NoFLA *no, const NoFLA *pai);
int tst_arvore_integra(const ArvoreRB *arvore);
int tst_preencher(ArvoreRB *arvore, int total, int padrao);
void tst_ligar(NoFLA *pai, NoFLA *esq, NoFLA *dir);

#endif
