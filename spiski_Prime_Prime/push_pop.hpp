#ifndef PUSH_POP_HPP
#define PUSH_POP_HPP

#include "List.hpp"
#include "defence_func.hpp"


void add_after(struct List_t *spisok, int kuda_add, int what_add, int *for_dump_index, int *operatii, int *argument_li, val_t *what_add_del);

void crown_on_head(struct List_t *spisok, int what_add, int *for_dump_index, int *operatii, val_t *what_add_del);

void chain_on_tail(struct List_t *spisok, int what_add, int *for_dump_index, int *operatii, val_t *what_add_del);

void delete_r(struct List_t *spisok, int number_val);

void first_element(struct List_t *spisok, int what_add,  int *for_dump_index, int *operatii, val_t *what_add_del);


#endif