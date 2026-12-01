#include "../include/persistencia.hpp"

#include <cstdio>
#include <cstdlib>

static int escrever_int(FILE *arquivo, int valor) {
    return fwrite(&valor, sizeof(int), 1, arquivo) == 1;
}

static int salvar(FILE *arquivo, const NoFLA *no) {
    if (no == NULL) return escrever_int(arquivo, MARCADOR_NULL);
    if (!escrever_int(arquivo, no->chave)) return 0;
    if (!escrever_int(arquivo, (int)no->cor)) return 0;

    //Salvo em pre-ordem: no, esq, dir
    return salvar(arquivo, no->esq) && salvar(arquivo, no->dir);
}

int rb_salvar(const ArvoreRB *arvore, const char *nome_arquivo) {
    FILE *arquivo = fopen(nome_arquivo, "wb");
    if (arquivo == NULL) return 0;
    int ok = salvar(arquivo, arvore->raiz);
    if (fclose(arquivo) != 0) ok = 0;
    return ok;
}

#define PROFUNDIDADE_MAXIMA 256 

static int carregar(FILE *arquivo, NoFLA *pai, NoFLA **saida, int profundidade) {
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

    if (!carregar(arquivo, no, &no->esq, profundidade + 1)) return 0;
    if (!carregar(arquivo, no, &no->dir, profundidade + 1)) return 0;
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
    int ok = carregar(arquivo, NULL, &raiz, 0);
    fclose(arquivo);

    if (!ok) {
        liberar(raiz);
        return 0;
    }

    ArvoreRB nova;
    nova.raiz = raiz;
    nova.rotacoes = 0;
    if (!rb_verificar(&nova).valida) { 
        liberar(raiz);
        return 0;
    }

    rb_destruir(arvore);
    arvore->raiz = raiz;
    arvore->rotacoes = 0;
    return 1;
}
