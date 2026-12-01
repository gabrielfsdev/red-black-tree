#include "../include/rbtree.hpp"
#include "../include/menu.hpp"

int main(void) {
    ArvoreRB t;
    rb_inicializar(&t);
    menu_loop(&t);  
    return 0;
}
