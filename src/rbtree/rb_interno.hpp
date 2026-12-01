#ifndef RB_INTERNO_HPP
#define RB_INTERNO_HPP

#include <cstddef>

#include "../../include/rbtree.hpp"

static inline Cor cor(const NoFLA *no) {
    return no == NULL ? PRETO : no->cor;
}

static inline NoFLA *&filho(NoFLA *no, bool direita) {
    return direita ? no->dir : no->esq;
}

void rb_trocar_filho(ArvoreRB *arvore, NoFLA *pai, NoFLA *antigo, NoFLA *novo);

void rb_rotacionar(ArvoreRB *arvore, NoFLA *no, bool para_esquerda);

#endif
