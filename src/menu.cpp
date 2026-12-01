#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include "../include/menu.hpp"
#include "../include/persistencia.hpp"

#define TAM_LINHA 256

static int ler_linha(char *buffer, int capacidade) {
    if (!fgets(buffer, capacidade, stdin)) return 0;

    char *quebra_de_linha = strchr(buffer, '\n');
    if (quebra_de_linha) {
        *quebra_de_linha = '\0';
    } else {
        int caractere;
        while ((caractere = getchar()) != '\n' && caractere != EOF) {}
    }
    return 1;
}

int menu_ler_inteiro(const char *prompt, int *valor) {
    char linha[TAM_LINHA];
    char *fim;

    if (prompt) {
        printf("%s", prompt);
        fflush(stdout);
    }
    if (!ler_linha(linha, sizeof linha)) return 0;

    long numero = strtol(linha, &fim, 10);
    if (fim == linha || *fim != '\0') return 0;
    if (numero < INT_MIN || numero > INT_MAX) return 0;

    *valor = (int)numero;
    return 1;
}

static int ler_chave(int *chave) {
    if (!menu_ler_inteiro("Chave: ", chave)) {
        printf("Entrada invalida.\n");
        return 0;
    }
    if (*chave == MARCADOR_NULL) {
        printf("A chave %d e reservada.\n", MARCADOR_NULL);
        return 0;
    }
    return 1;
}

static int ler_nome_arquivo(char *nome, int capacidade) {
    printf("Nome do arquivo: ");
    fflush(stdout);
    if (!ler_linha(nome, capacidade) || nome[0] == '\0') {
        printf("Nome de arquivo invalido.\n");
        return 0;
    }
    return 1;
}

void menu_exibir(void) {
    printf("\n===== ARVORE RUBRO-NEGRA =====\n\n");
    printf("1. Inserir chave\n");
    printf("2. Buscar chave\n");
    printf("3. Remover chave\n");
    printf("4. Exibir em-ordem\n");
    printf("5. Exibir arvore (indentada)\n");
    printf("6. Minimo e Maximo\n");
    printf("7. Altura e numero de nos\n");
    printf("8. Verificar propriedades\n");
    printf("9. Salvar em arquivo binario\n");
    printf("10. Carregar de arquivo binario\n");
    printf("0. Sair\n\n");
    printf("==============================\n");
    printf("Escolha uma opcao: ");
    fflush(stdout);
}

static const char *texto_status(int ok) {
    return ok ? "OK" : "FALHOU";
}

static void opcao_inserir(ArvoreRB *arvore) {
    int chave;
    if (!ler_chave(&chave)) return;

    int resultado = rb_inserir(arvore, chave);
    if (resultado == 1) {
        printf("Chave %d inserida.\n", chave);
    } else if (resultado == 0) {
        printf("A chave %d ja existe.\n", chave);
    } else {
        printf("Erro de memoria.\n");
    }
}

static void opcao_buscar(ArvoreRB *arvore) {
    int chave;
    if (!ler_chave(&chave)) return;

    if (rb_buscar(arvore, chave)) {
        printf("Chave %d encontrada.\n", chave);
    } else {
        printf("Chave %d nao encontrada.\n", chave);
    }
}

static void opcao_remover(ArvoreRB *arvore) {
    int chave;
    if (!ler_chave(&chave)) return;

    if (rb_remover(arvore, chave)) {
        printf("Chave %d removida.\n", chave);
    } else {
        printf("Chave %d nao existe.\n", chave);
    }
}

static void opcao_em_ordem(ArvoreRB *arvore) {
    rb_em_ordem(arvore->raiz);
    printf("\n");
}

static void opcao_exibir_arvore(ArvoreRB *arvore) {
    rb_imprimir_indentado(arvore->raiz, 0);
}

static void opcao_min_max(ArvoreRB *arvore) {
    printf("Minimo: %d\n", rb_minimo(arvore->raiz)->chave);
    printf("Maximo: %d\n", rb_maximo(arvore->raiz)->chave);
}

static void opcao_altura_nos(ArvoreRB *arvore) {
    printf("Altura: %d\n", rb_altura(arvore->raiz));
    printf("Numero de nos: %d\n", rb_contar_nos(arvore->raiz));
}

static void opcao_verificar(ArvoreRB *arvore) {
    ResultadoVerificacao verificacao = rb_verificar(arvore);

    printf("1. Cores validas:      %s\n", texto_status(verificacao.prop1_cores_validas));
    printf("2. Raiz preta:         %s\n", texto_status(verificacao.prop2_raiz_preta));
    printf("3. Folhas pretas:      %s\n", texto_status(verificacao.prop3_folhas_pretas));
    printf("4. Sem vermelho duplo: %s\n", texto_status(verificacao.prop4_sem_vermelho_duplo));
    printf("5. Altura negra:       %s\n", texto_status(verificacao.prop5_altura_negra));
    printf("Arvore %s.\n", verificacao.valida ? "VALIDA" : "INVALIDA");
}

static void opcao_salvar(ArvoreRB *arvore) {
    char nome[TAM_LINHA];
    if (!ler_nome_arquivo(nome, sizeof nome)) return;

    if (rb_salvar(arvore, nome)) {
        printf("Arvore salva em \"%s\".\n", nome);
    } else {
        printf("Falha ao salvar \"%s\".\n", nome);
    }
}

static void opcao_carregar(ArvoreRB *arvore) {
    char nome[TAM_LINHA];
    if (!ler_nome_arquivo(nome, sizeof nome)) return;

    if (rb_carregar(arvore, nome)) {
        printf("Arvore carregada de \"%s\".\n", nome);
    } else {
        printf("Falha ao carregar \"%s\".\n", nome);
    }
}

void menu_executar(ArvoreRB *arvore, OpcaoMenu opcao) {

    int precisa_de_nos = (opcao == OPCAO_EM_ORDEM || opcao == OPCAO_EXIBIR_ARVORE || opcao == OPCAO_MIN_MAX);
    if (precisa_de_nos && arvore->raiz == NULL) {
        printf("Arvore vazia.\n");
        return;
    }

    switch (opcao) {
    case OPCAO_INSERIR:       opcao_inserir(arvore);       break;
    case OPCAO_BUSCAR:        opcao_buscar(arvore);        break;
    case OPCAO_REMOVER:       opcao_remover(arvore);       break;
    case OPCAO_EM_ORDEM:      opcao_em_ordem(arvore);      break;
    case OPCAO_EXIBIR_ARVORE: opcao_exibir_arvore(arvore); break;
    case OPCAO_MIN_MAX:       opcao_min_max(arvore);       break;
    case OPCAO_ALTURA_NOS:    opcao_altura_nos(arvore);    break;
    case OPCAO_VERIFICAR:     opcao_verificar(arvore);     break;
    case OPCAO_SALVAR:        opcao_salvar(arvore);        break;
    case OPCAO_CARREGAR:      opcao_carregar(arvore);      break;
    case OPCAO_SAIR:                                       break;
    default:                  printf("Opcao invalida.\n");
    }
}

void menu_loop(ArvoreRB *arvore) {
    int opcao;

    while (true) {
        menu_exibir();

        if (!menu_ler_inteiro(NULL, &opcao)) {
            if (feof(stdin)) break;
            printf("Opcao invalida.\n");
            continue;
        }
        if (opcao == OPCAO_SAIR) break;

        menu_executar(arvore, (OpcaoMenu)opcao);
    }

    rb_destruir(arvore);
    printf("Memoria liberada. Encerrando.\n");
}
