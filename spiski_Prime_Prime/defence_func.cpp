#include "defence_func.hpp"

void defence_realloc(struct List_t *spisok)
{
    AsserT(spisok == NULL, );

    if(spisok->capacity == (spisok->size + 1))
    {
        size_t new_capacity = (spisok->capacity) * 2;


        spisok->slot = (struct Slot_t*) realloc(spisok->slot, new_capacity * sizeof(struct Slot_t));
        AsserT(spisok->slot == NULL, );


        for (size_t i = spisok->capacity; i < new_capacity; ++i)
        {
            spisok->slot[i].back_dor = -1;
            spisok->slot[i].value = POISON;
            spisok->slot[i].next_ahead = (int)(i + 1);
        }

        spisok->slot[spisok->free_shka].next_ahead = (int)spisok->capacity;
        spisok->slot[new_capacity - 1].next_ahead = 0;


        spisok->capacity = new_capacity;
    }
}


void first_li(struct List_t *spisok, int what_add,  int *for_dump_index, int *operatii, val_t *what_add_del)
{
    AsserT(spisok == NULL, );
    
    if(spisok->size == 0)
        first_element(spisok, what_add, for_dump_index, operatii, what_add_del);
}


void print_ting_debug(struct List_t *spisok)
{  
    printf("\nPREV     VALUE     NEXT     HEAD     TAIL\n");
    for (size_t i = 0; i < spisok->capacity; ++i)
    {
        printf("\n %d        %d       %d       %d        %d\n", spisok->slot[i].back_dor, spisok->slot[i].value, spisok->slot[i].next_ahead, spisok->slot[0].next_ahead, spisok->slot[0].back_dor);
    }
}


void user_printf(struct List_t *spisok)
{
    for (size_t i = 1; i < spisok->capacity; ++i)
        if(spisok->slot[i].back_dor != -1)
            printf("%d\n", spisok->slot[i].value);
}
