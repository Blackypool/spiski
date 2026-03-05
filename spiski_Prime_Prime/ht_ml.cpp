#include "ht_ml.hpp"

// static const struct operatio oper[] = 
// {
//     {"bez kommentariev", CMD_BEZ_KOMM},
//     {"ADD to HEAD",      CMD_ADD_HEAD},
//     {"ADD to TAIL",      CMD_ADD_TAIL},
//     {"ADD after",        CMD_ADD_AFTE},
//     {"DELETE",           CMD_DEL_ITER},
//     {"First add",        CMD_ADD_FIST},
// };


void go_to_html(int skolko_kartinok, val_t *what_add_del, int *operatii, int *argument_li)
{
    *what_add_del = *operatii + *argument_li;
    

    // for(int i = 0; i < skolko_kartinok; ++i)
    // {
    //     printf("what_add_del[%d] = %d\n", i, what_add_del[i]);
    //     printf("operatii[%d] = %d\n", i, operatii[i]);
    //     printf("argument_li[%d] = %d\n\n", i, argument_li[i]);
    // }

    FILE *fp_out = fopen("go_to_html.html", "w");
    AsserT(fp_out == NULL, );

    fprintf(fp_out, "<!DOCTYPE html>\n<html>\n<head>\n    <meta charset = \"UTF-8\">\n</head>\n<body>\n    <div class = \"image-container\">\n");

    for(int i = 0; i < skolko_kartinok; ++i)
    {
        // if(operatii[i] == CMD_ADD_AFTE)
        // {
        //     fprintf(fp_out, "        <h1> %d is %s %d</h1>\n", what_add_del[i], oper[operatii[i]].opera, argument_li[i]);
            fprintf(fp_out, "        <img src = \"try_try_%d.png\" alt = \"testik\" vspace = \"40\">\n\n" , i);
        // }

        // else 
        // {
        //     fprintf(fp_out, "        <h1> %d is %s </h1>\n", what_add_del[i], oper[operatii[i]].opera);
        //     fprintf(fp_out, "        <img src = \"try_try_%d.png\" alt = \"testik\" vspace = \"40\">\n\n" , i);
        // }

        fprintf(fp_out, "        <h1>__________________________________________________________________________________________________________________________________</h1>\n");
    }

    fprintf(fp_out, "    </div>\n</body>\n</html>");

    fclose(fp_out);

    system("open go_to_html.html");
}




// массив с номерами совершенных операций

