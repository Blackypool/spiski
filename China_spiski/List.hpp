#ifndef LIST_HPP
#define LIST_HPP

typedef int val_t;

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

#include "constr_distr.hpp"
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



struct Node_t
{
    struct Node_t *prev;

    val_t value;

    struct Node_t *next;
};


struct List_t
{
    size_t size = 0;

    struct Node_t *head;
    struct Node_t *tail;
};


enum calcic
{
    Error_in_constr = 0x00000001,

    Error_in_distrc = 0x00000010,
};

#endif