#include "../include/rbtree.hpp"
#include "../include/menu.hpp"

int main() {
    ArvoreRB arvore;
    rb_inicializar(&arvore);
    menu_loop(&arvore);
    return 0;
}
