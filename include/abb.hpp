#ifndef ABB_HPP
#define ABB_HPP

/* ABB simples (sem balanceamento), usada como baseline nos experimentos. */

typedef struct NoABB {
    int chave;
    struct NoABB *esq;
    struct NoABB *dir;
} NoABB;

typedef struct ABB {
    NoABB *raiz;
} ABB;

void   abb_inicializar(ABB *t);
void   abb_destruir(ABB *t);
int    abb_inserir(ABB *t, int chave);        /* 1 = inserido, 0 = ja existe, -1 = erro */
NoABB *abb_buscar(const ABB *t, int chave);
int    abb_remover(ABB *t, int chave);        /* 1 = removido, 0 = nao existe */
int    abb_altura(const NoABB *no);           /* arvore vazia = 0 */
int    abb_contar_nos(const NoABB *no);

#endif 
