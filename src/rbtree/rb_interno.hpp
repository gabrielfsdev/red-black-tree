#ifndef RB_INTERNO_HPP
#define RB_INTERNO_HPP

#include <cstddef>

#include "../../include/rbtree.hpp"

static inline Cor cor(const NoFLA *n) {
    return n == NULL ? PRETO : n->cor;
}

static inline NoFLA *&filho(NoFLA *n, bool direita) {
    return direita ? n->dir : n->esq;
}

void rb_trocar_filho(ArvoreRB *t, NoFLA *pai, NoFLA *antigo, NoFLA *novo);

void rb_rotacionar(ArvoreRB *t, NoFLA *no, bool para_esquerda);

#endif
