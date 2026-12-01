#include "../include/persistencia.hpp"

#include <cstdio>
#include <cstdlib>

/* ---------- Salvar (pre-ordem) ---------- */

static int escrever_int(FILE *arquivo, int valor) {
    return fwrite(&valor, sizeof(int), 1, arquivo) == 1;
}

static int salvar_rec(FILE *arquivo, const NoFLA *no) {
    if (no == NULL) return escrever_int(arquivo, MARCADOR_NULL);
    if (!escrever_int(arquivo, no->chave)) return 0;
    if (!escrever_int(arquivo, (int)no->cor)) return 0;
    return salvar_rec(arquivo, no->esq) && salvar_rec(arquivo, no->dir);
}

int rb_salvar(const ArvoreRB *arvore, const char *nome_arquivo) {
    FILE *arquivo = fopen(nome_arquivo, "wb");
    if (arquivo == NULL) return 0;
    int ok = salvar_rec(arquivo, arvore->raiz);
    if (fclose(arquivo) != 0) ok = 0;
    return ok;
}

/* ---------- Carregar ---------- */

#define PROFUNDIDADE_MAXIMA 256 /* protege contra arquivos corrompidos */

/* Retorna 1 em sucesso; *saida recebe o no lido (NULL para marcador). */
static int carregar_rec(FILE *arquivo, NoFLA *pai, NoFLA **saida, int profundidade) {
    int chave;
    *saida = NULL;
    if (profundidade > PROFUNDIDADE_MAXIMA) return 0;
    if (fread(&chave, sizeof(int), 1, arquivo) != 1) return 0;
    if (chave == MARCADOR_NULL) return 1;

    int cor;
    if (fread(&cor, sizeof(int), 1, arquivo) != 1) return 0;
    if (cor != VERMELHO && cor != PRETO) return 0;

    NoFLA *no = rb_criar_no(chave, (Cor)cor);
    if (no == NULL) return 0;
    no->pai = pai;
    *saida = no;

    if (!carregar_rec(arquivo, no, &no->esq, profundidade + 1)) return 0;
    if (!carregar_rec(arquivo, no, &no->dir, profundidade + 1)) return 0;
    return 1;
}

static void liberar(NoFLA *no) {
    if (no == NULL) return;
    liberar(no->esq);
    liberar(no->dir);
    free(no);
}

int rb_carregar(ArvoreRB *arvore, const char *nome_arquivo) {
    FILE *arquivo = fopen(nome_arquivo, "rb");
    if (arquivo == NULL) return 0;

    NoFLA *raiz = NULL;
    int ok = carregar_rec(arquivo, NULL, &raiz, 0);
    fclose(arquivo);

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

    rb_destruir(arvore);
    arvore->raiz = raiz;
    arvore->rotacoes = 0;
    return 1;
}
