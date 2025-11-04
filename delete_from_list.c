#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#include "delete_from_list.h"
#include "../list_operations.h"

enum ProgramReturn PopFront(struct List* list) {

    assert(list != NULL);

    int front_ind = list -> list_node[0].next_index;
    return Delete(front_ind, list);

}

enum ProgramReturn PopBack(struct List* list) {

    assert(list != NULL);

    int back_ind = list -> list_node[0].prev_index;
    return Delete(back_ind, list);

}

