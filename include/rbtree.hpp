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

typedef enum Cor { VERMELHO, PRETO } Cor;

typedef struct NoFLA {
    int chave;
    Cor cor;
    struct NoFLA *esq;
    struct NoFLA *dir;
    struct NoFLA *pai;
} NoFLA;

typedef struct ArvoreRB {
    NoFLA *raiz;
    long rotacoes;
} ArvoreRB;

void rb_inicializar(ArvoreRB *arvore);
void rb_destruir(ArvoreRB *arvore);  
NoFLA *rb_criar_no(int chave, Cor cor);

void rb_rotacao_esquerda(ArvoreRB *arvore, NoFLA *no);
void rb_rotacao_direita(ArvoreRB *arvore, NoFLA *no);

int rb_inserir(ArvoreRB *arvore, int chave);         
NoFLA *rb_buscar(const ArvoreRB *arvore, int chave); 
int rb_remover(ArvoreRB *arvore, int chave);        

NoFLA *rb_minimo(const NoFLA *no); 
NoFLA *rb_maximo(const NoFLA *no); 
int rb_altura(const NoFLA *no);
int rb_contar_nos(const NoFLA *no);

void rb_em_ordem(const NoFLA *no);                      
void rb_imprimir_indentado(const NoFLA *no, int nivel); 

typedef struct ResultadoVerificacao {
    int prop1_cores_validas;
    int prop2_raiz_preta;
    int prop3_folhas_pretas; 
    int prop4_sem_vermelho_duplo;
    int prop5_altura_negra;
    int valida; 
} ResultadoVerificacao;

ResultadoVerificacao rb_verificar(const ArvoreRB *arvore);

#endif