#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>
#include "list_private.h"
#include "graphical_debugger.h"

ErrorType ListInit(ListParametrs* list_par, const int size_list) {

    if (list_par == NULL) return NULL_POINTER_TO_LIST_PAR;

    ErrorType error = SUCCESS;
    (list_par -> list)  = (struct List*)calloc(size_list, sizeof(struct List));

    if ((list_par -> list) == NULL) error |= MEMORY_ALLOCATION_ERROR;

    for (int i = 1; i < SIZE_LIST - 1; i++) {
        list_par -> list[i].next_index = i + 1;
        list_par -> list[i].prev_index = -1;
    }
    list_par -> list[SIZE_LIST - 1].prev_index = -1;

    list_par -> list[0].next_index = 0;
    list_par -> list[0].prev_index = 0;

    list_par -> free_data[0] = 1;
    list_par -> free_data[1] = 2;

    list_par -> len_list = 0;

    return error;

}

void ListDestroy(ListParametrs* list_par, ErrorType* error) {

    if (list_par == NULL) *error |=  NULL_POINTER_TO_LIST_PAR;

    free(list_par -> list);
    (list_par -> list) = NULL;

    list_par -> len_list    = 0;
    list_par -> free_data[0] = 0;
    list_par -> free_data[1] = 0;

}

ErrorType ListVerify(ListParametrs* list_par) {

    if (list_par == NULL) return NULL_POINTER_TO_LIST_PAR;
    ErrorType error_list_par = SUCCESS;

    if ((list_par -> list) == NULL)
        error_list_par |= NULL_POINTER_TO_LIST;

    if ((list_par -> free_data[0]) >= SIZE_LIST)
        error_list_par |= ERROR_FREE_DATA;

    if ((list_par -> free_data[1]) >= SIZE_LIST)
        error_list_par |= ERROR_FREE_DATA;

    if ((list_par -> list[list_par -> len_list].next_index) >= SIZE_LIST)
        error_list_par |= ERROR_NEXT_INDEX;

    if ((list_par -> list[list_par -> len_list].prev_index) >= SIZE_LIST)
        error_list_par |= ERROR_PREV_INDEX;

    return error_list_par;

}

void DumpList(ListParametrs* list_par, const char* file, const int line) {

    assert(file     != NULL);
    assert(list_par != NULL);

    GraphDump(list_par, file, line);

}


