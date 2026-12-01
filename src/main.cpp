#include <cstdio>
#include <cstring>

#include "../include/experimentos.hpp"
#include "../include/menu.hpp"
#include "../include/rbtree.hpp"
#include "../include/testes.hpp"

int main(int argc, char **argv) {
    if (argc > 1 && strcmp(argv[1], "--testes") == 0) {
        return testes_executar_todos() == 0 ? 0 : 1;
    }
    if (argc > 1 && strcmp(argv[1], "--experimentos") == 0) {
        exp_executar_todos();
        return 0;
    }
    if (argc > 1) {
        printf("Uso: %s [--testes | --experimentos]\n", argv[0]);
        return 1;
    }

    ArvoreRB arvore;
    rb_inicializar(&arvore);
    menu_loop(&arvore);
    return 0;
}
