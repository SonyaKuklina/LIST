#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "delete_from_list.h"

void DeleteFromBegin(ListParametrs* list_par, ErrorType* error, int pos) {

    if (list_par == NULL) *error |=  NULL_POINTER_TO_LIST_PAR;
    if (error == NULL)    *error |=  NULL_POINTER;

    list_par -> list[0].next_index = list_par -> list[pos].next_index;
    list_par -> list[list_par -> list[0].next_index].prev_index = 0;
    list_par -> list[pos].prev_index = -1;
    list_par -> list[pos].next_index = list_par -> free_data[0];

    list_par -> free_data[0] = pos;
    list_par -> free_data[1] = list_par -> list[pos].next_index;

    (list_par -> len_list)--;

}

void DeleteFromEnd(ListParametrs* list_par, ErrorType* error, int pos) {

    if (list_par == NULL) *error |=  NULL_POINTER_TO_LIST_PAR;
    if (error == NULL)    *error |=  NULL_POINTER;

    list_par -> list[0].prev_index = list_par -> list[pos].prev_index;
    list_par -> list[list_par -> list[0].prev_index].next_index = 0;
    list_par -> list[pos].prev_index = -1;
    list_par -> list[pos].next_index = list_par -> free_data[0];

    list_par -> free_data[0] = pos;
    list_par -> free_data[1] = list_par -> list[pos].next_index;

    (list_par -> len_list)--;

}

bool DeleteFromEdges(ListParametrs* list_par, ErrorType* error, int pos) {

    if (list_par == NULL) *error |=  NULL_POINTER_TO_LIST_PAR;
    if (error == NULL)    *error |=  NULL_POINTER;

    if (pos == (list_par -> list[0].next_index)) {

        DeleteFromBegin(list_par, error, pos);
        return true;

    }

    if (pos == (list_par -> list[0].prev_index)) {

        DeleteFromEnd(list_par, error, pos);
        return true;

    }

    return false;

}
void DeleteFromCenter(ListParametrs* list_par, ErrorType* error, int pos) {

    if (list_par == NULL) *error |=  NULL_POINTER_TO_LIST_PAR;
    if (error == NULL)    *error |=  NULL_POINTER;

    list_par -> list[list_par -> list[pos].prev_index].next_index = list_par -> list[pos].next_index;
    list_par -> list[list_par -> list[pos].next_index].prev_index = list_par -> list[pos].prev_index;
    list_par -> list[pos].prev_index = -1;
    list_par -> list[pos].next_index = list_par -> free_data[0];

}

void UpdateFreeDataAfterDelete(ListParametrs* list_par, ErrorType* error, int pos) {

    if (list_par == NULL) *error |=  NULL_POINTER_TO_LIST_PAR;
    if (error == NULL)    *error |=  NULL_POINTER;

    list_par -> free_data[0] = pos;
    list_par -> free_data[1] = list_par -> list[pos].next_index;

    (list_par -> len_list)--;

}

