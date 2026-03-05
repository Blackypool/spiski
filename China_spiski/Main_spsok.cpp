#include "List.hpp"


int main()
{
    struct List_t spisok = {};

    int number_of_zapusk = 0;
    int err = 0;

    err = constructor_sp(&spisok);
    AsserT(err != 0, 1);

    err = add_in_tail(&spisok, 52);
    AsserT(err != 0, 1);
    ffprintff(&spisok, "добавили %d в хвост", &number_of_zapusk, 52);

    err = add_in_head(&spisok, 23);
    AsserT(err != 0, 1);
    ffprintff(&spisok, "добавили %d в голову", &number_of_zapusk, 23);

    err = add_in_tail(&spisok, 313);
    AsserT(err != 0, 1);
    ffprintff(&spisok, "добавили 313 в хвост", &number_of_zapusk);

    err = add_in_tail(&spisok, 312);
    AsserT(err != 0, 1);
    ffprintff(&spisok, "добавили %d в хвост", &number_of_zapusk, 312);

    err = add_in_head(&spisok, 345);
    AsserT(err != 0, 1);
    ffprintff(&spisok, "добавили 345 в голову", &number_of_zapusk);

    err = add_after(&spisok, 111, spisok.head->next->next);
    AsserT(err != 0, 1);
    ffprintff(&spisok, "добавили 111 после следующего элемента после головы", &number_of_zapusk);

    err = add_before(&spisok, 222, spisok.tail->next->next);
    AsserT(err != 0, 1);
    ffprintff(&spisok, "добавили 222 после после хвоста(перед элементом который после хвоста)", &number_of_zapusk);

    err = delete_r(&spisok, spisok.head->next);
    AsserT(err != 0, 1);
    ffprintff(&spisok, "удалили элемент после головы", &number_of_zapusk);

    user_printf(&spisok);

    err = distruct_last_list(&spisok, spisok.head);
    AsserT(err != 0, 1);

    go_to_html(number_of_zapusk);

    return 0;
}
