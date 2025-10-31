#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "insert_to_list.h"

void InsertAtBegin(ListParametrs* list_par, ErrorType* error, int pos) {

    if (list_par == NULL) *error |=  NULL_POINTER_TO_LIST_PAR;
    if (error == NULL)    *error |=  NULL_POINTER;

    list_par -> list[0].prev_index = list_par -> free_data[0];
    list_par -> list[list_par -> free_data[0]].prev_index = pos;
    list_par -> list[list_par -> free_data[0]].next_index = 0;
    list_par -> list[pos].next_index = list_par -> free_data[0];

    list_par -> free_data[0] = list_par -> free_data[1];
    list_par -> free_data[1] = list_par -> list[list_par -> free_data[0]].next_index;

    (list_par -> len_list)++;

}

void InsertAtEnd(ListParametrs* list_par, ErrorType* error, int pos) {

    if (list_par == NULL) *error |=  NULL_POINTER_TO_LIST_PAR;
    if (error == NULL)    *error |=  NULL_POINTER;

    list_par -> list[list_par -> free_data[0]].next_index = list_par -> list[0].next_index;
    list_par -> list[list_par -> free_data[0]].prev_index = -1;
    list_par -> list[list_par -> list[0].next_index].prev_index = list_par -> free_data[0];
    list_par -> list[0].next_index = list_par -> free_data[0];

    list_par -> free_data[0] = list_par -> free_data[1];
    list_par -> free_data[1] = list_par -> list[list_par -> free_data[0]].next_index;

    (list_par -> len_list)++;

}

bool InsertAtEdges(ListParametrs* list_par, ErrorType* error, int pos) {

    if (list_par == NULL) *error |=  NULL_POINTER_TO_LIST_PAR;
    if (error == NULL)    *error |=  NULL_POINTER;

    if (pos == (list_par -> list[0].prev_index)) {

        InsertAtBegin(list_par, error, pos);
        return true;

    }

    else if (pos == 0) {

        InsertAtEnd(list_par, error, pos);
        return true;

    }

    return false;

}

void InsertAtCenter(ListParametrs* list_par, ErrorType* error, int pos) {

    if (list_par == NULL) *error |=  NULL_POINTER_TO_LIST_PAR;
    if (error == NULL)    *error |=  NULL_POINTER;

    list_par -> list[list_par -> free_data[0]].next_index = list_par -> list[pos].next_index;
    list_par -> list[list_par -> list[pos].next_index].prev_index = list_par -> free_data[0];
    list_par -> list[pos].next_index = list_par -> free_data[0];
    list_par -> list[list_par -> free_data[0]].prev_index = pos;

}

void UpdateFreeDataAfterInsert(ListParametrs* list_par, ErrorType* error) {

    if (list_par == NULL) *error |=  NULL_POINTER_TO_LIST_PAR;
    if (error == NULL)    *error |=  NULL_POINTER;

    list_par -> free_data[0] = list_par -> free_data[1];
    list_par -> free_data[1] = list_par -> list[list_par -> free_data[0]].next_index;

    (list_par -> len_list)++;

}
