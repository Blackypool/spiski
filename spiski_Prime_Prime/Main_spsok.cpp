#include "List.hpp"

#define capa_city 20

int main()
{
    
    val_t masiva_val[capa_city] = {23, 54, 75, 891, 777, 5488, 228, 12};
    
    struct List_t spisok = {};

    int number_of_zapusk = 0;

    int operatii[capa_city] = {};
    int argument_li[capa_city] = {};
    val_t what_add_del[capa_city] = {};

    int for_dump_index = 0;

    constructor_list(&spisok, capa_city, &for_dump_index);
    ffprintff(&spisok, &number_of_zapusk, "constructor_list");

    int value_m = 9;
    first_element(&spisok, value_m, ARGS_NO_F);
    ffprintff(&spisok, &number_of_zapusk, "добавили первый элемент %d", value_m);   //vfprintf +...


    for(size_t i = 0; i < capa_city; ++i)
    {
        crown_on_head(&spisok, masiva_val[i], ARGS_NO_F);

        ffprintff(&spisok, &number_of_zapusk, "добавили %d в голову/ через цикл/", masiva_val[i]);
    }


    crown_on_head(&spisok, 111, ARGS_NO_F);
    ffprintff(&spisok, &number_of_zapusk, "добавили 111 в голову");


    //errorchik
    spisok.slot[2].next_ahead = 300;
    
    chain_on_tail(&spisok, 333, ARGS_NO_F);
    ffprintff(&spisok, &number_of_zapusk, "добавили 333 в хвост");

    add_after(&spisok, 3, 3456, ARGS_FULL);
    ffprintff(&spisok, &number_of_zapusk, "добавиди 3456 после 3");


    distruct_last_list(&spisok);

    go_to_html(number_of_zapusk, what_add_del, operatii, argument_li);

    return 0;
}
