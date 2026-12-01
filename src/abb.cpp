#include <cstdlib>

#include "../include/abb.hpp"

void abb_inicializar(ABB *arvore) {
    arvore->raiz = NULL;
}

void abb_destruir(ABB *arvore) {
    NoABB *atual = arvore->raiz;
    while (atual != NULL) {
        if (atual->esq != NULL) {
            NoABB *esquerdo = atual->esq;
            atual->esq = esquerdo->dir;
            esquerdo->dir = atual;
            atual = esquerdo;
        } else {
            NoABB *proximo = atual->dir;
            free(atual);
            atual = proximo;
        }
    }
    arvore->raiz = NULL;
}

int abb_inserir(ABB *arvore, int chave) {
    NoABB **ligacao = &arvore->raiz;
    while (*ligacao != NULL) {
        if (chave == (*ligacao)->chave) return 0;
        ligacao = chave < (*ligacao)->chave ? &(*ligacao)->esq : &(*ligacao)->dir;
    }

    NoABB *novo = (NoABB *)malloc(sizeof(NoABB));
    if (novo == NULL) return -1;
    novo->chave = chave;
    novo->esq = NULL;
    novo->dir = NULL;
    *ligacao = novo;
    return 1;
}

NoABB *abb_buscar(const ABB *arvore, int chave) {
    NoABB *no = arvore->raiz;
    while (no != NULL && no->chave != chave) {
        no = chave < no->chave ? no->esq : no->dir;
    }
    return no;
}

int abb_remover(ABB *arvore, int chave) {
    NoABB **ligacao = &arvore->raiz;
    while (*ligacao != NULL && (*ligacao)->chave != chave) {
        ligacao = chave < (*ligacao)->chave ? &(*ligacao)->esq : &(*ligacao)->dir;
    }

    NoABB *alvo = *ligacao;
    if (alvo == NULL) return 0;

    if (alvo->esq == NULL) {
        *ligacao = alvo->dir;
    } else if (alvo->dir == NULL) {
        *ligacao = alvo->esq;
    } else {
        NoABB **ligacao_sucessor = &alvo->dir;
        while ((*ligacao_sucessor)->esq != NULL) {
            ligacao_sucessor = &(*ligacao_sucessor)->esq;
        }
        NoABB *sucessor = *ligacao_sucessor;
        *ligacao_sucessor = sucessor->dir;
        sucessor->esq = alvo->esq;
        sucessor->dir = alvo->dir;
        *ligacao = sucessor;
    }
    free(alvo);
    return 1;
}

typedef struct ItemPilha {
    const NoABB *no;
    int nivel;
} ItemPilha;

static void medir(const NoABB *raiz, int *altura, int *total) {
    *altura = 0;
    *total = 0;
    if (raiz == NULL) return;

    int capacidade = 64;
    int topo = 0;
    ItemPilha *pilha = (ItemPilha *)malloc(sizeof(ItemPilha) * capacidade);
    if (pilha == NULL) {
        *altura = -1;
        *total = -1;
        return;
    }

    pilha[topo].no = raiz;
    pilha[topo].nivel = 1;
    topo++;

    while (topo > 0) {
        topo--;
        const NoABB *no = pilha[topo].no;
        int nivel = pilha[topo].nivel;
        (*total)++;
        if (nivel > *altura) *altura = nivel;

        if (topo + 2 > capacidade) {
            capacidade *= 2;
            ItemPilha *maior = (ItemPilha *)realloc(pilha, sizeof(ItemPilha) * capacidade);
            if (maior == NULL) {
                free(pilha);
                *altura = -1;
                *total = -1;
                return;
            }
            pilha = maior;
        }
        if (no->dir != NULL) {
            pilha[topo].no = no->dir;
            pilha[topo].nivel = nivel + 1;
            topo++;
        }
        if (no->esq != NULL) {
            pilha[topo].no = no->esq;
            pilha[topo].nivel = nivel + 1;
            topo++;
        }
    }
    free(pilha);
}

int abb_altura(const NoABB *no) {
    int altura;
    int total;
    medir(no, &altura, &total);
    return altura;
}

int abb_contar_nos(const NoABB *no) {
    int altura;
    int total;
    medir(no, &altura, &total);
    return total;
}
