#ifndef STRUCT_LIST
#define STRUCT_LIST

#include "add_func.h"
#define FREE_DATA_SIZE 2

struct List {

    int curr_element;
    int next_index;
    int prev_index;

};

struct ListParametrs {

    struct List* list;
    size_t len_list;
    int free_data[FREE_DATA_SIZE];

};

typedef struct ListParametrs ListParametrs;

#endif
