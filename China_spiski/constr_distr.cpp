#include "constr_distr.hpp"


int constructor_sp(struct List_t *spisok)
{
    AsserT(spisok == NULL, 1);

    spisok->head = NULL;
    spisok->tail = NULL;
    spisok->size = 0;

    return 0;
}


struct Node_t* create_node(struct List_t *spisok, val_t value)
{
    AsserT(spisok == NULL, NULL);

    struct Node_t* new_node = (struct Node_t*)calloc(1, sizeof(struct Node_t));
    AsserT(new_node == NULL, NULL);

    new_node->value = value;

    (spisok->size)++;

    return new_node;
}


int add_in_head(struct List_t *spisok, val_t value)
{
    AsserT(spisok == NULL, Error_in_constr);

    if(spisok->size == 0)
    {
        first_el(spisok, value);
        AsserT(spisok != 0, Error_in_constr);
    }

    else
    {
        struct Node_t *new_node = create_node(spisok, value);
        AsserT(new_node == NULL, Error_in_constr);

        new_node->next = spisok->head;
        new_node->prev = spisok->tail;

        spisok->head->prev = new_node;
        spisok->tail->next = new_node;

        spisok->head = new_node;
    }

    return 0;
}


int add_in_tail(struct List_t *spisok, val_t value)
{
    AsserT(spisok == NULL, Error_in_constr);

    if(spisok->size == 0)
        first_el(spisok, value);

    else
    {
        struct Node_t *new_node = create_node(spisok, value);
        AsserT(new_node == NULL, Error_in_constr);

        new_node->next = spisok->head;
        new_node->prev = spisok->tail;

        spisok->head->prev = new_node;
        spisok->tail->next = new_node;

        spisok->tail = new_node;
    }

    return 0;
}


int add_after(struct List_t *spisok, val_t value, struct Node_t *node_before)
{
    AsserT(spisok == NULL, Error_in_constr);
    AsserT(node_before == NULL, Error_in_constr);

    struct Node_t *new_node = create_node(spisok, value);
    AsserT(new_node == NULL, Error_in_constr);

    new_node->next = node_before->next;
    new_node->prev = node_before;

    node_before->next->prev = new_node;
    node_before->next = new_node;

    return 0;
}


int add_before(struct List_t *spisok, val_t value, struct Node_t *node_after)
{
    AsserT(spisok == NULL, Error_in_constr);
    AsserT(node_after == NULL, Error_in_constr);

    struct Node_t *new_node = create_node(spisok, value);
    AsserT(new_node == NULL, Error_in_constr);

    new_node->prev = node_after->prev;
    new_node->next = node_after;

    node_after->prev->next = new_node;
    node_after->prev = new_node;

    return 0;
}


int first_el(struct List_t *spisok, val_t value)
{
    AsserT(spisok == NULL, Error_in_constr);

    struct Node_t *new_node = create_node(spisok, value);
    AsserT(new_node == NULL, Error_in_constr);

    spisok->head = new_node;
    spisok->tail = new_node;

    spisok->head->next = new_node;
    spisok->head->prev = new_node;

    return 0;
}


int delete_r(struct List_t *spisok, struct Node_t *no_de_lete)
{
    AsserT(spisok == NULL, Error_in_constr);
    if(spisok->size == 1)
    {
        spisok->size = 0;
        free(spisok->head);
        spisok->head = NULL;
        spisok->tail = NULL;

        return 0;
    }

    if(no_de_lete == spisok->head)
        spisok->head = no_de_lete->next;


    if(no_de_lete == spisok->tail)
        spisok->tail = no_de_lete->prev;


    no_de_lete->next->prev = no_de_lete->prev;
    no_de_lete->prev->next = no_de_lete->next;

    (spisok->size)--;

    free(no_de_lete);
    no_de_lete = NULL;

    return 0;
}


void user_printf(struct List_t *spisok)
{
    AsserT(spisok == NULL, );

    struct Node_t *fict = spisok->head->next;

    printf("{%p} = [%d]\n", spisok->head, spisok->head->value);

    while(fict != spisok->head)
    {
        printf("{%p} = [%d]\n", fict, fict->value);

        fict = fict->next;
    }
}


int distruct_last_list(struct List_t *spisok, struct Node_t *now_ptr)   //передаем указатель на голову
{
    AsserT(spisok == NULL, Error_in_distrc);

    struct Node_t *fict = now_ptr;
    struct Node_t *fict_fict = NULL;

    for(size_t i = 0; i < spisok->size; ++i)
    {
        fict_fict = fict;
        fict = fict->next;

        free(fict_fict);
        fict_fict = NULL;
    }

    spisok->head = NULL;
    spisok->tail = NULL;

    spisok->size = 0;

    return 0;
}
