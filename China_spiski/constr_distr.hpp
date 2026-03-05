#ifndef CONSTRUCTOR_DISTR_HPP
#define CONSTRUCTOR_DISTR_HPP

#include "List.hpp"


int constructor_sp(struct List_t *spisok);

int distruct_last_list(struct List_t *spisok, struct Node_t *now_ptr);

int delete_r(struct List_t *spisok, struct Node_t *no_de_lete);

int first_el(struct List_t *spisok, val_t value);

int add_before(struct List_t *spisok, val_t value, struct Node_t *node_after);

int add_after(struct List_t *spisok, val_t value, struct Node_t *node_before);

int add_in_tail(struct List_t *spisok, val_t value);

int add_in_head(struct List_t *spisok, val_t value);

struct Node_t* create_node(struct List_t *spisok, val_t value);

void user_printf(struct List_t *spisok);


#endif