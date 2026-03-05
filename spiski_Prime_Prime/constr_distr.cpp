#include "constr_distr.hpp"


int constructor_list(struct List_t *spisok, size_t capa_city, int *for_dump_index)
{
    AsserT(spisok == NULL, Error_in_constr);

    spisok->capacity = capa_city;

    spisok->slot = (struct Slot_t*)calloc(capa_city, sizeof(struct Slot_t));
    AsserT(spisok->slot == NULL, Error_in_constr);


    spisok->slot[0].back_dor = 0;
    spisok->slot[0].value = 0;
    spisok->slot[0].next_ahead = 0;


    for (size_t i = 1; i < capa_city - 1; ++i)
    {
        spisok->slot[i].back_dor = -1;
        spisok->slot[i].value = POISON;
        spisok->slot[i].next_ahead = (int)i + 1;
    }


    spisok->slot[capa_city - 1].back_dor = -1;
    spisok->slot[capa_city - 1].value = POISON;
    spisok->slot[capa_city - 1].next_ahead = 0; //последний на себя??

    spisok->size = 0;

    spisok->free_shka = 1;

    //print_ting_debug(spisok);
    (*for_dump_index)++;
    
    return 0;
}

int distruct_last_list(struct List_t *spisok)
{
    AsserT(spisok == NULL, Error_in_distrc);

    spisok->size = 0;
    spisok->capacity = 0;

    spisok->free_shka = 0;

    free(spisok->slot);
    spisok->slot = NULL;

    return 0;
}
