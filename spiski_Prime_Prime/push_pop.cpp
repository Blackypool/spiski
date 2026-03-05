#include "push_pop.hpp"


void add_after(struct List_t *spisok, int kuda_add, int what_add, int *for_dump_index, int *operatii, int *argument_li, val_t *what_add_del)
{
    *for_dump_index = *operatii + *argument_li + *what_add_del;
    defence_realloc(spisok);

    // operatii[*for_dump_index] = CMD_ADD_AFTE;
    // argument_li[*for_dump_index] = kuda_add;
    // what_add_del[*for_dump_index] = what_add;
    // (*for_dump_index)++;

    AsserT(spisok == NULL, );

    if(kuda_add >= spisok->slot[0].back_dor)
        return perror("posle hvosta dobavit nelzya;\n\n use another func");

    int fr_ee = spisok->free_shka;

    spisok->free_shka = spisok->slot[fr_ee].next_ahead; //меняем фришку на сохраненную в новой ячейке

    spisok->slot[fr_ee].back_dor = kuda_add;
    spisok->slot[fr_ee].value = what_add;
    spisok->slot[fr_ee].next_ahead = spisok->slot[kuda_add].next_ahead;


    spisok->slot[spisok->slot[kuda_add].next_ahead].back_dor = fr_ee;   //у следующего меняем предыдущий
    
    spisok->slot[kuda_add].next_ahead = fr_ee;   //некст у того куда = новый 

    (spisok->size)++;
}


void crown_on_head(struct List_t *spisok, int what_add, int *for_dump_index, int *operatii, val_t *what_add_del)
{
    // add_after(spisok, , what_add);
    defence_realloc(spisok);

    // operatii[*for_dump_index] = CMD_ADD_HEAD;
    // what_add_del[*for_dump_index] = what_add;
    // (*for_dump_index)++;

    AsserT(spisok == NULL, );

    first_li(spisok, what_add, for_dump_index, operatii, what_add_del);

    if(spisok->slot[spisok->slot[0].back_dor].next_ahead != 0)
        spisok->slot[spisok->slot[0].back_dor].next_ahead = 0;


    int fr_ee = spisok->free_shka;

    spisok->slot[spisok->slot[0].next_ahead].back_dor = fr_ee;

    
    spisok->free_shka = spisok->slot[fr_ee].next_ahead;


    spisok->slot[fr_ee].back_dor = 0;
    spisok->slot[fr_ee].value = what_add;
    spisok->slot[fr_ee].next_ahead = spisok->slot[0].next_ahead;
    

    spisok->slot[0].next_ahead = fr_ee;

    (spisok->size)++;
}


void chain_on_tail(struct List_t *spisok, int what_add, int *for_dump_index, int *operatii, val_t *what_add_del)
{
    defence_realloc(spisok);

    // operatii[*for_dump_index] = CMD_ADD_TAIL;
    // what_add_del[*for_dump_index] = what_add;
    // (*for_dump_index)++;

    AsserT(spisok == NULL, );

    first_li(spisok, what_add, for_dump_index, operatii, what_add_del);

    // defence_realloc(spisok);

    int fr_ee = spisok->free_shka;  //указатель на свободную ячейку

    spisok->slot[spisok->slot[0].back_dor].next_ahead = fr_ee;   //у последнего указатель на свободный потом свободный заполняем


    spisok->free_shka = spisok->slot[fr_ee].next_ahead;


    spisok->slot[fr_ee].back_dor = spisok->slot[0].back_dor;
    spisok->slot[fr_ee].value = what_add;
    spisok->slot[fr_ee].next_ahead = 0;    //потом распечатку пока некст != поизон     //некст =0??


    spisok->slot[0].back_dor = fr_ee;    //сместили хвост

    (spisok->size)++;
}


void delete_r(struct List_t *spisok, int number_val)
{
    if(spisok->size == 0)
        return perror("delete is pustogo nezya");

    AsserT(spisok == NULL, );
    //переменные на большие штуки
    spisok->slot[spisok->slot[number_val].back_dor].next_ahead = spisok->slot[number_val].next_ahead;   //у предыдущего  меняем указатель на следующий

    spisok->slot[spisok->slot[number_val].next_ahead].back_dor = spisok->slot[number_val].back_dor;     //у следующего меняем указатель на предыдущий


    spisok->slot[number_val].value = POISON;     //обнуляем данный элемент

    spisok->slot[number_val].back_dor = -1;

    spisok->slot[number_val].next_ahead = spisok->free_shka;    //указатель на следующий = первый свободный

    spisok->free_shka = number_val;      //свободный теперь этот

    (spisok->size)--;
}


void first_element(struct List_t *spisok, int what_add,  int *for_dump_index, int *operatii, val_t *what_add_del)
{
    *for_dump_index = *operatii + *what_add_del;
    // operatii[*for_dump_index] = CMD_ADD_FIST;
    // what_add_del[*for_dump_index] = what_add;
    // (*for_dump_index)++;
    
    AsserT(spisok == NULL, );

    spisok->slot[1].back_dor = 0;
    spisok->slot[1].value = what_add;
    spisok->slot[1].next_ahead = 0;

    spisok->slot[0].next_ahead = 1;
    spisok->slot[0].back_dor = 1;
    (spisok->free_shka)++;

    (spisok->size)++;
}
