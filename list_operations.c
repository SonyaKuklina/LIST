#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "add_func.h"
#include "list_operations.h"
#include "InsertToList\insert_to_list.h"
#include "DeleteFromList\delete_from_list.h"
#include "list_private.h"

enum ProgramReturn InsertAfter(int element, int pos, struct List* list) {

    assert(list != NULL);
    assert(pos < list -> capacity);

    if (ListVerify(list) != SUCCESS) return INCORRECT;

    if (list -> free_data >= (list -> capacity) - 1) {
        if (ReallocList(list) == INCORRECT) return INCORRECT;
    }

    list -> list_node[list -> free_data].curr_element = element;

    int free_data_next = list -> list_node[list -> free_data].next_index;
    list -> list_node[list -> free_data].next_index = list -> list_node[pos].next_index;
    list -> list_node[pos].next_index = list -> free_data;
    list -> list_node[list -> free_data].prev_index = pos;
    list -> list_node[list -> list_node[list -> free_data].next_index].prev_index = list -> free_data;
    list -> free_data = free_data_next;

    return CORRECT;

}

enum ProgramReturn InsertBefore(int element, int pos, struct List* list) {

    assert(list != NULL);
    assert(pos < (list -> capacity));
    if (ListVerify(list) != SUCCESS) return INCORRECT;

    if (list -> free_data >= (list -> capacity) - 1) {
        if (ReallocList(list) == INCORRECT) return INCORRECT;
    }

    list -> list_node[list -> free_data].curr_element = element;

    int free_data_next = list -> list_node[list -> free_data].next_index;
    list -> list_node[list -> free_data].next_index = pos;
    list -> list_node[list -> free_data].prev_index = list -> list_node[pos].prev_index;
    list -> list_node[list -> list_node[pos].prev_index].next_index = list -> free_data;
    list -> list_node[pos].prev_index = list -> free_data;
    list -> free_data = free_data_next;

    return CORRECT;

}

enum ProgramReturn Delete(int pos, struct List* list) {

    assert(list != NULL);
    assert(pos < (list -> capacity));

    if (ListVerify(list) != SUCCESS) return INCORRECT;

    list -> list_node[list -> list_node[pos].prev_index].next_index = list -> list_node[pos].next_index;
    list -> list_node[list -> list_node[pos].next_index].prev_index = list -> list_node[pos].prev_index;
    list -> list_node[pos].next_index = list -> free_data;
    list -> list_node[pos].prev_index = -1;
    list -> free_data = pos;

    return CORRECT;

}

