#ifndef ABB_HPP
#define ABB_HPP

typedef struct NoABB {
    int chave;
    struct NoABB *esq;
    struct NoABB *dir;
} NoABB;

typedef struct ABB {
    NoABB *raiz;
} ABB;

void abb_inicializar(ABB *arvore);
void abb_destruir(ABB *arvore);
int abb_inserir(ABB *arvore, int chave); 
NoABB *abb_buscar(const ABB *arvore, int chave);
int abb_remover(ABB *arvore, int chave); 
int abb_altura(const NoABB *no);        
int abb_contar_nos(const NoABB *no);

#endif
