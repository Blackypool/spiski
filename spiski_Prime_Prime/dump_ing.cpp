#include "dump_ing.hpp"

//dot -Tpng list_dump.dot -o try_try.png//


void ffprintff(struct List_t* spisok, int *number_of_zapusk, const char* text, ...)
{
    AsserT(spisok == NULL, );

    char str[25] = {};
    snprintf(str, sizeof str, "list_dump_%d.dot", *number_of_zapusk);

    FILE *fp_out = fopen(str, "w");
    AsserT(fp_out == NULL, );

    fprintf(fp_out, "digraph\n{\nrankdir=LR;\nnodesep=0.4;\nranksep=1.0;\n  node [shape = \"star\", style = \"filled\", \
                fillcolor = \"#dc143c\", fontcolor = \"#ffffffff\"];\n");


    fprintf(fp_out, "  labelloc=\"t\";\n");
    fprintf(fp_out, "  label=\"HEAD: %d\\nTAIL: %d\\nCAPACITY: %zu\\nSIZE: %zu\\nFREE: %d\\n", spisok->slot[0].next_ahead, \
        spisok->slot[0].back_dor, spisok->capacity, spisok->size, spisok->free_shka);



    va_list ap;

    va_start(ap, text);
    
    vfprintf(fp_out, text, ap);

    va_end(ap);


    fprintf(fp_out, "\";\n");

//\nlabel2 =\"TAIL = %d\";\nlabel3 =\"CAPACITY = %zu\";\nlabel4 =\"SIZE = %zu\";\nlabelloc=t;\nlabel5 =\"FREE = %d\";\n", spisok->slot[0].next_ahead, spisok->slot[0].back_dor, spisok->capacity, spisok->size, spisok->free_shka);


    //заполняем ячейки
    fprintf(fp_out, "   case_0  [label = \" i = 0 | val = %d |   {Tail = %d | Head = %d}\", shape = \"rectangle\", style = \"rounded\", \
                style = \"filled\", fillcolor = \"#00FFFF\", fontcolor = \"#000000\", shape = Mrecord];\n", spisok->slot[0].value, \
                    spisok->slot[0].back_dor, spisok->slot[0].next_ahead);


    for (size_t i = 1; i < spisok->capacity; ++i)
    {
        if(spisok->slot[i].back_dor == -1)
        {                                       //7FFFD4    7FFFD4
            fprintf(fp_out, "   case_%zu  [label = \" i = %zu | val = %d |   {prev = %d | next = %d}\", shape = \"rectangle\", style = \"rounded\", \
                style = \"filled\", fillcolor = \"#7FFFD4\", fontcolor = \"#000000\", shape = Mrecord];\n", i, i, spisok->slot[i].value, \
                    spisok->slot[i].back_dor, spisok->slot[i].next_ahead);
        }
        else fprintf(fp_out, "   case_%zu  [label = \" i = %zu | val = %d |   {prev = %d | next = %d}\", shape = \"rectangle\", style = \"rounded\", \
                style = \"filled\", fillcolor = \"#9a9ffaff\", fontcolor = \"#000000\", shape = Mrecord];\n", i, i, spisok->slot[i].value, \
                    spisok->slot[i].back_dor, spisok->slot[i].next_ahead);
    }

    //выравниваем    
    fprintf(fp_out, "\n\n   {edge[style = \"invis\", weight = 100000];\n");

    for (size_t i = 0; i < spisok->capacity; ++i)
        if(i != spisok->capacity - 1)
            fprintf(fp_out, "   case_%zu->case_%zu;\n", i, i + 1);

    fprintf(fp_out, "   }\n");


    //POISON
    fprintf(fp_out, "   case_666  [label = \"POISON\", shape = \"rectangle\", style = \"filled\", fillcolor = \"#000080\", fontcolor = \"#ffffff\"];\n");

    //FREE
    fprintf(fp_out, "\n    FREE [shape = \"diamond\", style = \"filled\", fillcolor = \"#48D1CC\"]\n");
    

    //ноль с тейлом и хэдэм                     //00FA9A
    fprintf(fp_out, "   case_0->case_%d[color = \"#00FFFF\", label = \"HEAD\", penwidth=3.0, weight = 10];\n", spisok->slot[0].next_ahead);
    fprintf(fp_out, "   case_0->case_%d[color = \"#00FFFF\", label = \"TAIL\", penwidth=3.0, weight = 10];\n", spisok->slot[0].back_dor  );


    //соединяем в нужном порядке
    for(size_t i = 1; i < spisok->capacity; ++i)
    {
        if(spisok->slot[i].back_dor != -1 && spisok->slot[i].back_dor != 0)
            fprintf(fp_out, "   case_%zu->case_%d[color = \"#FF0000\", weight = 10];\n", i, spisok->slot[i].back_dor ); //, constraint = false

        if(spisok->slot[i].back_dor != -1 && spisok->slot[i].next_ahead != 0)
            fprintf(fp_out, "   case_%zu->case_%d[color = \"#0000FF\", weight = 10];\n", i, spisok->slot[i].next_ahead);
    }

    // fprintf(fp_out, "{rank = same; FREE case_%d}\n", spisok->free_shka);
    fprintf(fp_out, "FREE->case_%d[color = \"#48D1CC\",  penwidth=3.0, weight = 10];\n", spisok->free_shka);

    //энд
    fprintf(fp_out, "\n}");

    fclose(fp_out);

    call_terminal(*number_of_zapusk);

    (*number_of_zapusk)++;
}


void call_terminal(int number_of_zapusk) 
{
    char apple_script[512] = {};

    snprintf(apple_script, sizeof(apple_script), "cd ~/Desktop/прога/spiski_Prime_Prime && dot -Tpng list_dump_%d.dot -o try_try_%d.png && \
        open try_try_%d.png", number_of_zapusk, number_of_zapusk, number_of_zapusk);
    
    system(apple_script);
}
