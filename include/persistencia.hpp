#ifndef PERSISTENCIA_HPP
#define PERSISTENCIA_HPP

#include "rbtree.hpp"
#define MARCADOR_NULL (-1)


int rb_salvar(const ArvoreRB *arvore, const char *nome_arquivo);

int rb_carregar(ArvoreRB *arvore, const char *nome_arquivo);

#endif
