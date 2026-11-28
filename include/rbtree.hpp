#ifndef RBTREE_HPP
#define RBTREE_HPP

/*
 * Arvore Rubro-Negra (Red-Black Tree)
 *
 * Propriedades:
 *  1. Todo no e vermelho ou preto.
 *  2. A raiz e preta.
 *  3. Toda folha (NULL) e preta.
 *  4. No vermelho tem dois filhos pretos.
 *  5. Todo caminho da raiz ate uma folha tem a mesma altura negra.
 */

typedef enum Cor {
    VERMELHO,
    PRETO
} Cor;

typedef struct NoFLA {
    int chave;
    Cor cor;
    struct NoFLA *esq;
    struct NoFLA *dir;
    struct NoFLA *pai;
} NoFLA;

/* Encapsula a raiz e o contador de rotacoes (usado nos experimentos). */
typedef struct ArvoreRB {
    NoFLA *raiz;
    long rotacoes;
} ArvoreRB;

/* ---------- Ciclo de vida ---------- */
void  rb_inicializar(ArvoreRB *t);
void  rb_destruir(ArvoreRB *t);               /* libera todos os nos */
NoFLA *rb_criar_no(int chave, Cor cor);       /* NULL se falhar malloc */

/* ---------- Rotacoes ---------- */
void  rb_rotacao_esquerda(ArvoreRB *t, NoFLA *x);
void  rb_rotacao_direita(ArvoreRB *t, NoFLA *y);

/* ---------- Operacoes principais ---------- */
int    rb_inserir(ArvoreRB *t, int chave);    /* 1 = inserido, 0 = ja existe, -1 = erro */
NoFLA *rb_buscar(const ArvoreRB *t, int chave);/* NULL se nao encontrada */
int    rb_remover(ArvoreRB *t, int chave);    /* 1 = removido, 0 = nao existe */

/* ---------- Consultas ---------- */
NoFLA *rb_minimo(const NoFLA *no);            /* menor no da subarvore */
NoFLA *rb_maximo(const NoFLA *no);            /* maior no da subarvore */
int    rb_altura(const NoFLA *no);            /* arvore vazia = 0 */
int    rb_contar_nos(const NoFLA *no);

/* ---------- Percursos / exibicao ---------- */
void  rb_em_ordem(const NoFLA *no);           /* imprime chaves crescentes */
void  rb_imprimir_indentado(const NoFLA *no, int nivel); /* ex.: 50[P] */

/* ---------- Verificacao das 5 propriedades ---------- */
typedef struct ResultadoVerificacao {
    int prop1_cores_validas;
    int prop2_raiz_preta;
    int prop3_folhas_pretas;     /* NULL e preto por definicao; sempre 1 */
    int prop4_sem_vermelho_duplo;
    int prop5_altura_negra;
    int valida;                  /* 1 se todas as propriedades valem */
} ResultadoVerificacao;

ResultadoVerificacao rb_verificar(const ArvoreRB *t);

#endif 