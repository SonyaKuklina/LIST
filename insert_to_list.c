#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#include "insert_to_list.h"
#include "../list_operations.h"

enum ProgramReturn PushFront(int element, struct List* list) {

    assert(list != NULL);

    return InsertAfter(element, 0, list);
}

enum ProgramReturn PushBack(int element, struct List* list) {

    assert(list != NULL);

    return InsertBefore(element, 0, list);
}
