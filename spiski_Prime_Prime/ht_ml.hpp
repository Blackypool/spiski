#ifndef FOR_HTML
#define FOR_HTML

#include "List.hpp"

void go_to_html(int skolko_kartinok, val_t *what_add_del, int *operatii, int *argument_li);

struct operatio
{
    char    opera[17];
    int     type;
};


enum OPER
{
    CMD_BEZ_KOMM = 0x0,

    CMD_ADD_HEAD = 0x1,
    CMD_ADD_TAIL = 0x2,

    CMD_ADD_AFTE = 0x3,

    CMD_DEL_ITER = 0x4,

    CMD_ADD_FIST = 0x5,
};

#endif