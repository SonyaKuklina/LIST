#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>
#include "list_operations.h"
#include "InsertToList\insert_to_list.h"
#include "DeleteFromList\delete_from_list.h"

int InsertToList(int element, int pos, struct ListParametrs* list_par, ErrorType* error) {

    if (list_par == NULL) *error |=  NULL_POINTER_TO_LIST_PAR;
    if (pos >= SIZE_LIST) *error |=  INDEX_OUT_OF_RANGE;
    if (error == NULL)    *error |=  NULL_POINTER;

    *error |= ListVerify(list_par);

    int insert_index = list_par -> free_data[0];
    list_par -> list[list_par -> free_data[0]].curr_element = element;

    if (InsertAtEdges(list_par, error, pos)) return insert_index;

    InsertAtCenter(list_par, error, pos);
    UpdateFreeDataAfterInsert(list_par, error);

    return insert_index;

}

void DeleteFromList(int pos, struct ListParametrs* list_par, ErrorType* error) {

    if (list_par == NULL) *error |=  NULL_POINTER_TO_LIST_PAR;
    if (error == NULL)    *error |=  NULL_POINTER;
    if (pos >= SIZE_LIST) *error |= INDEX_OUT_OF_RANGE;

    *error |= ListVerify(list_par);

    if (DeleteFromEdges(list_par, error, pos)) return;

    DeleteFromCenter(list_par, error, pos);
    UpdateFreeDataAfterDelete(list_par, error, pos);

}

