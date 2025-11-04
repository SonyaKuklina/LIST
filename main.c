#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "struct_list.h"
#include "add_func.h"
#include "list_operations.h"
#include "list_private.h"
#include "InsertToList\insert_to_list.h"
#include "DeleteFromList\delete_from_list.h"

#define DUMP_LIST(x) DumpList((x), __FILE__, __LINE__)
const int size_list = 15;

int main(void) {

    struct List list = {};
    ErrorType error = ListInit(&list, size_list);
    if (error) {
        return INCORRECT;
    }

    if (InsertAfter(10, 0, &list) == CORRECT) DUMP_LIST(&list);
    else return INCORRECT;
    if (InsertAfter(20, 1, &list) == CORRECT) DUMP_LIST(&list);
    else return INCORRECT;
    if (InsertAfter(123, 0, &list) == CORRECT) DUMP_LIST(&list);
    else return INCORRECT;
    if (InsertAfter(34, 1, &list) == CORRECT) DUMP_LIST(&list);
    else return INCORRECT;
    // index_el = InsertToList(50, 4, &list_par, &error);
    // DUMP_LIST(&list_par);
    // index_el = InsertToList(60, 5, &list_par, &error);
    // DUMP_LIST(&list_par);
    // index_el = InsertToList(70, 6, &list_par, &error);
    // DUMP_LIST(&list_par);
    // index_el = InsertToList(35, 3, &list_par, &error);
    // DUMP_LIST(&list_par);
    if (Delete(1, &list) == CORRECT) DUMP_LIST(&list);
    else return INCORRECT;
    if (Delete(3, &list) == CORRECT) DUMP_LIST(&list);
    else return INCORRECT;
    if (PushBack(1000, &list) == CORRECT) DUMP_LIST(&list);
    else return INCORRECT;
    // index_el = InsertToList(55, 4, &list_par, &error);
    // DUMP_LIST(&list_par);

    ListDestroy(&list, &error);

    return CORRECT;

}
