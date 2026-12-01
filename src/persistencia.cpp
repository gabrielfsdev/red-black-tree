#include "../include/persistencia.hpp"

#include <cstdio>
#include <cstdlib>

/* ---------- Salvar (pre-ordem) ---------- */

static int escrever_int(FILE *f, int v) {
    return fwrite(&v, sizeof(int), 1, f) == 1;
}

static int salvar_rec(FILE *f, const NoFLA *n) {
    if (n == NULL) return escrever_int(f, MARCADOR_NULL);
    if (!escrever_int(f, n->chave)) return 0;
    if (!escrever_int(f, (int)n->cor)) return 0;
    return salvar_rec(f, n->esq) && salvar_rec(f, n->dir);
}

int rb_salvar(const ArvoreRB *t, const char *nome_arquivo) {
    FILE *f = fopen(nome_arquivo, "wb");
    if (f == NULL) return 0;
    int ok = salvar_rec(f, t->raiz);
    if (fclose(f) != 0) ok = 0;
    return ok;
}

/* ---------- Carregar ---------- */

#define PROFUNDIDADE_MAXIMA 256 /* protege contra arquivos corrompidos */

/* Retorna 1 em sucesso; *saida recebe o no lido (NULL para marcador). */
static int carregar_rec(FILE *f, NoFLA *pai, NoFLA **saida, int profundidade) {
    int chave;
    *saida = NULL;
    if (profundidade > PROFUNDIDADE_MAXIMA) return 0;
    if (fread(&chave, sizeof(int), 1, f) != 1) return 0;
    if (chave == MARCADOR_NULL) return 1;

    int cor;
    if (fread(&cor, sizeof(int), 1, f) != 1) return 0;
    if (cor != VERMELHO && cor != PRETO) return 0;

    NoFLA *n = rb_criar_no(chave, (Cor)cor);
    if (n == NULL) return 0;
    n->pai = pai;
    *saida = n;

    if (!carregar_rec(f, n, &n->esq, profundidade + 1)) return 0;
    if (!carregar_rec(f, n, &n->dir, profundidade + 1)) return 0;
    return 1;
}

static void liberar(NoFLA *n) {
    if (n == NULL) return;
    liberar(n->esq);
    liberar(n->dir);
    free(n);
}

int rb_carregar(ArvoreRB *t, const char *nome_arquivo) {
    FILE *f = fopen(nome_arquivo, "rb");
    if (f == NULL) return 0;

    NoFLA *raiz = NULL;
    int ok = carregar_rec(f, NULL, &raiz, 0);
    fclose(f);

    if (!ok) {
        liberar(raiz);
        return 0;
    }

    ArvoreRB nova;
    nova.raiz = raiz;
    nova.rotacoes = 0;
    if (!rb_verificar(&nova).valida) { /* arquivo com arvore invalida */
        liberar(raiz);
        return 0;
    }

    rb_destruir(t);
    t->raiz = raiz;
    t->rotacoes = 0;
    return 1;
}
