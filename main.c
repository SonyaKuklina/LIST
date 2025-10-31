#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "struct_list.h"
#include "add_func.h"
#include "list_operations.h"
#include "list_private.h"

#define DUMP_LIST(x) DumpList((x), __FILE__, __LINE__)

int main() {

    struct ListParametrs list_par = {};
    ErrorType error = ListInit(&list_par, SIZE_LIST);

    if (error) {
        ListDestroy(&list_par, &error);
        return INCORRECT;
    }
    int index_el = InsertToList(10, 0, &list_par, &error);
    DUMP_LIST(&list_par);
    int index_el1 = InsertToList(20, 1, &list_par, &error);
    DUMP_LIST(&list_par);
    index_el = InsertToList(30, 2, &list_par, &error);
    DUMP_LIST(&list_par);
    index_el = InsertToList(40, 3, &list_par, &error);
    DUMP_LIST(&list_par);
    index_el = InsertToList(50, 4, &list_par, &error);
    DUMP_LIST(&list_par);
    index_el = InsertToList(60, 5, &list_par, &error);
    DUMP_LIST(&list_par);
    index_el = InsertToList(70, 6, &list_par, &error);
    DUMP_LIST(&list_par);
    index_el = InsertToList(35, 3, &list_par, &error);
    DUMP_LIST(&list_par);
    DeleteFromList(5, &list_par, &error);
    DUMP_LIST(&list_par);
    DeleteFromList(7, &list_par, &error);
    DUMP_LIST(&list_par);
    index_el = InsertToList(55, 4, &list_par, &error);
    DUMP_LIST(&list_par);

    ListDestroy(&list_par, &error);

    return CORRECT;

}
