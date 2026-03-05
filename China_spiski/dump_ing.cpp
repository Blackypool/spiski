#include "dump_ing.hpp"
#include <stdarg.h>

void ffprintff(struct List_t* spisok, const char* text, int *number_of_zapusk, ...)
{
    AsserT(spisok == NULL, );

    char str[25] = {};
    snprintf(str, sizeof str, "list_dump_%d.dot", *number_of_zapusk);

    FILE *fp_out = fopen(str, "w");
    AsserT(fp_out == NULL, );

    fprintf(fp_out, "digraph\n{\nrankdir=LR;\nnodesep=0.4;\nranksep=1.0;\n  node [shape = \"star\", style = \"filled\", \
                fillcolor = \"#dc143c\", fontcolor = \"#ffffffff\"];\n");


    fprintf(fp_out, "  labelloc=\"t\";\n");
    fprintf(fp_out, "  label=\"");
    

    va_list ap;

    va_start(ap, number_of_zapusk);
    
    vfprintf(fp_out, text, ap);

    va_end(ap);
    
    fprintf(fp_out, "\nHEAD: %p = [%d]\nTAIL: %p = [%d]\nSIZE: %zu\";\n", spisok->head, spisok->head->value, \
                spisok->tail, spisok->tail->value, spisok->size);


    fprintf(fp_out, "   case_%p  [label = \"val = %d |   {prev = %p | next = %p}\", shape = \"rectangle\", style = \"rounded\", \
        style = \"filled\", fillcolor = \"#7FFFD4\", fontcolor = \"#000000\", shape = Mrecord];\n", spisok->head, spisok->head->value,\
            spisok->head->prev, spisok->head->next);


    struct Node_t *fict = spisok->head->next;
    //заполняем ячейки
    while(fict != spisok->head)
    { 
                                        //7FFFD4    7FFFD4
        fprintf(fp_out, "   case_%p  [label = \"val = %d |   {prev = %p | next = %p}\", shape = \"rectangle\", style = \"rounded\", \
            style = \"filled\", fillcolor = \"#7FFFD4\", fontcolor = \"#000000\", shape = Mrecord];\n", fict, fict->value,\
                fict->prev, fict->next);

        fict = fict->next;
    }

    //выравниваем    
    fprintf(fp_out, "\n\n   {edge[style = \"invis\", weight = 100000];\n");

    fict = spisok->head->next;
    while(fict != spisok->head)
    {
        fprintf(fp_out, "   case_%p->case_%p;\n", fict, fict->next);
        fprintf(fp_out, "   case_%p->case_%p;\n", fict->next, fict);
        fict = fict->next;
    }

    fprintf(fp_out, "   }\n");


    //HEAD/TAIL
    fprintf(fp_out, "   case_111  [label = \"HEAD\", shape = \"rectangle\", style = \"filled\", fillcolor = \"#000080\", fontcolor = \"#ffffff\"];\n");
    fprintf(fp_out, "   case_111->case_%p[color = \"#0000FF\", weight = 10];\n", spisok->head);

    fprintf(fp_out, "   case_222  [label = \"TAIL\", shape = \"rectangle\", style = \"filled\", fillcolor = \"#000080\", fontcolor = \"#ffffff\"];\n");
    fprintf(fp_out, "   case_222->case_%p[color = \"#0000FF\", weight = 10];\n", spisok->tail);


    //соединяем в нужном порядке
    // fprintf(fp_out, "   case_%p->case_%p[color = \"#0000FF\", weight = 10];\n", spisok->head, spisok->head->prev);

    fict = spisok->head->next;
    while(fict != spisok->head)
    {
        fprintf(fp_out, "   case_%p->case_%p[color = \"#0000FF\", weight = 10];\n", fict, fict->next);
        fprintf(fp_out, "   case_%p->case_%p[color = \"#0000FF\", weight = 10];\n", fict->next, fict);
        fict = fict->next;
    }


    //энд
    fprintf(fp_out, "\n}");

    fclose(fp_out);

    call_terminal(*number_of_zapusk);

    (*number_of_zapusk)++;
}


void call_terminal(int number_of_zapusk) 
{
    char apple_script[512] = {};

    snprintf(apple_script, sizeof(apple_script), "cd ~/Desktop/прога/China_spiski && dot -Tpng list_dump_%d.dot -o try_try_%d.png && \
        open try_try_%d.png", number_of_zapusk, number_of_zapusk, number_of_zapusk);
    
    system(apple_script);
}
