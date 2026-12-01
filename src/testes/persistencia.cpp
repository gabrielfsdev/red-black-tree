#include <cstdio>

#include "../../include/interno/testes_interno.hpp"
#include "../../include/experimentos.hpp"
#include "../../include/persistencia.hpp"

#define ARQUIVO_TESTE "teste_arvore.bin"

static void escrever_inteiros(const char *nome, const int *valores, int quantidade) {
    FILE *arquivo = fopen(nome, "wb");
    if (arquivo == NULL) return;
    fwrite(valores, sizeof(int), quantidade, arquivo);
    fclose(arquivo);
}

static void conferir_carga_recusada(const char *descricao, const char *nome, int *falhas) {
    ArvoreRB arvore;
    rb_inicializar(&arvore);
    tst_preencher(&arvore, 5, PADRAO_CRESCENTE);

    tst_conferir_padrao(rb_carregar(&arvore, nome) == 0, descricao, "carga recusada", falhas);
    tst_conferir_padrao(tst_arvore_integra(&arvore) && rb_contar_nos(arvore.raiz) == 5, descricao,
                        "arvore anterior permanece intacta", falhas);
    rb_destruir(&arvore);
}

int teste_persistencia() {
    int falhas = 0;

    const int tamanhos[6] = {0, 1, 2, 10, 500, 1000};
    int todos_identicos = 1;
    for (int i = 0; i < 6; i++) {
        if (!exp_persistencia(tamanhos[i], ARQUIVO_TESTE)) todos_identicos = 0;
    }
    tst_conferir(todos_identicos, "salvar e carregar devolve arvore identica", &falhas);

    ArvoreRB original;
    ArvoreRB carregada;
    rb_inicializar(&original);
    rb_inicializar(&carregada);
    tst_preencher(&original, 300, PADRAO_EMBARALHADO);
    int salvou = rb_salvar(&original, ARQUIVO_TESTE);
    int carregou = rb_carregar(&carregada, ARQUIVO_TESTE);
    tst_conferir(salvou && carregou, "salvar e carregar retornam 1", &falhas);
    tst_conferir(tst_arvore_integra(&carregada),
                 "arvore carregada e integra (inclui ponteiros pai)", &falhas);
    tst_conferir(rb_contar_nos(carregada.raiz) == rb_contar_nos(original.raiz),
                 "arvore carregada tem o mesmo numero de nos", &falhas);
    rb_destruir(&original);
    rb_destruir(&carregada);

    conferir_carga_recusada("arquivo inexistente", "arquivo_que_nao_existe.bin", &falhas);

    const int truncado[2] = {5, PRETO};
    escrever_inteiros(ARQUIVO_TESTE, truncado, 2);
    conferir_carga_recusada("arquivo truncado", ARQUIVO_TESTE, &falhas);

    const int cor_invalida[4] = {5, 7, MARCADOR_NULL, MARCADOR_NULL};
    escrever_inteiros(ARQUIVO_TESTE, cor_invalida, 4);
    conferir_carga_recusada("cor invalida no arquivo", ARQUIVO_TESTE, &falhas);

    const int raiz_vermelha[4] = {5, VERMELHO, MARCADOR_NULL, MARCADOR_NULL};
    escrever_inteiros(ARQUIVO_TESTE, raiz_vermelha, 4);
    conferir_carga_recusada("arvore invalida no arquivo", ARQUIVO_TESTE, &falhas);

    const int um_no[4] = {5, PRETO, MARCADOR_NULL, MARCADOR_NULL};
    escrever_inteiros(ARQUIVO_TESTE, um_no, 4);
    rb_inicializar(&carregada);
    tst_preencher(&carregada, 5, PADRAO_CRESCENTE);
    tst_conferir(rb_carregar(&carregada, ARQUIVO_TESTE) == 1, "arquivo valido e aceito", &falhas);
    tst_conferir(rb_contar_nos(carregada.raiz) == 1 && carregada.raiz->chave == 5,
                 "carga substitui a arvore anterior", &falhas);
    rb_destruir(&carregada);

    remove(ARQUIVO_TESTE);
    return falhas;
}
