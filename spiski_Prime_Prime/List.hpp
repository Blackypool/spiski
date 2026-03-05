#ifndef LIST_HPP
#define LIST_HPP

typedef int val_t;

#define skip_warn *for_dump_index = *operatii + *argument_li

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include <getopt.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <stdarg.h>

#include "defence_func.hpp"
#include "constr_distr.hpp"
#include "push_pop.hpp"
#include "dump_ing.hpp"
#include "ht_ml.hpp"


#define POISON 666

#define ARGS_FULL &for_dump_index, operatii, argument_li, what_add_del
#define ARGS_NO_F &for_dump_index, operatii, what_add_del

#define AsserT(what_need, retern)  \
            if(what_need){  \
                fprintf(stderr, "\nerror in line, %s:%d\n", __FILE__, __LINE__);  \
                return retern;  \
            }



struct Slot_t
{
    int back_dor = 0;

    val_t value = 0;

    int next_ahead = 0;
};


struct List_t
{
    size_t size = 0;            //for realloc
    size_t capacity = 0;        //размер 

    int free_shka = 0;          //номер свободного элемента

    struct Slot_t *slot = 0;    //массив структур
};


enum calcic
{
    Error_in_constr = 0x00000001,

    Error_in_distrc = 0x00000010,
};

#endif