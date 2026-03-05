#ifndef DEF_F_HPP
#define DEF_F_HPP

#include "List.hpp"

void defence_realloc(struct List_t *spisok);

void user_printf(struct List_t *spisok);

void print_ting_debug(struct List_t *spisok);

void first_li(struct List_t *spisok, int what_add,  int *for_dump_index, int *operatii, val_t *what_add_del);


#endif