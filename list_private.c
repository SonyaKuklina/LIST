#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>
#include "list_private.h"
#include "graphical_debugger.h"

ErrorType ListInit(List* list, const int size_list) {

    if (list == NULL) return NULL_POINTER_TO_LIST_PAR;

    ErrorType error = SUCCESS;
    (list -> list_node)  = (struct ListNode*)calloc(size_list, sizeof(struct ListNode));
    assert(list -> list_node != NULL);

    list -> capacity = size_list;

    for (int i = 1; i < size_list - 1; i++) {
        list -> list_node[i].next_index = i + 1;
        list -> list_node[i].prev_index = -1;
        list -> list_node[i].phys_index = i;
    }
    list -> list_node[size_list - 1].prev_index = -1;
    list -> list_node[size_list - 1].next_index = 0;
    list -> list_node[size_list - 1].phys_index = size_list - 1;
    list -> list_node[0].next_index = 0;
    list -> list_node[0].prev_index = 0;

    list -> free_data = 1;

    return error;

}

void ListDestroy(List* list, ErrorType* error) {

    assert(list != NULL);

    free(list -> list_node);
    (list -> list_node) = NULL;

    list -> capacity = 0;
    list -> free_data = 0;

}

ErrorType ListVerify(List* list) {

    if (list == NULL) return NULL_POINTER_TO_LIST_PAR;
    ErrorType error_list_par = SUCCESS;

    if ((list -> list_node) == NULL)
        error_list_par |= NULL_POINTER_TO_LIST;

    //if ((list -> free_data) >= (list -> capacity))
        //error_list_par |= ERROR_FREE_DATA;

   // if ((list -> list_node[list -> ].next_index) >= (list -> capacity))
        //error_list_par |= ERROR_NEXT_INDEX;

    //if ((list -> list_node[list -> len_list].prev_index) >= (list -> capacity))
        //error_list_par |= ERROR_PREV_INDEX;

    return error_list_par;

}

void DumpList(List* list, const char* file, const int line) {

    assert(file != NULL);
    assert(list != NULL);

    GraphicalDumpList(list, file, line);

}

enum ProgramReturn ReallocList(struct List* list) {

    if (ListVerify(list) != SUCCESS) return INCORRECT;

    struct ListNode* old_list_ptr = list -> list_node;
    assert(old_list_ptr != NULL);

    struct ListNode* new_list_ptr = (struct ListNode*)realloc(old_list_ptr,
                                    ((list -> capacity) * 2) * sizeof(struct ListNode));
    if (new_list_ptr == NULL) {
        free(old_list_ptr);
        return INCORRECT;
    }

    old_list_ptr = new_list_ptr;
    (list -> list_node) = old_list_ptr;
    if (InitReallocatedList(list) != SUCCESS) return INCORRECT;
    return CORRECT;

}

ErrorType InitReallocatedList(List* list) {

    if (list == NULL) return NULL_POINTER_TO_LIST_PAR;

    ErrorType error = SUCCESS;
    size_t size_list = (list -> capacity);

    for (int i = size_list - 1; i < size_list * 2 - 1; i++) {
        list -> list_node[i].next_index = i + 1;
        list -> list_node[i].prev_index = -1;
        list -> list_node[i].phys_index = i;
    }
    list -> list_node[size_list * 2 - 1].prev_index = -1;
    list -> list_node[size_list * 2 - 1].next_index = 0;
    list -> list_node[size_list * 2 - 1].phys_index = size_list * 2 - 1;

    list -> free_data = size_list - 1;
    size_list *= 2;
    list -> capacity = size_list;

    return error;

}


