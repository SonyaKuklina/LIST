#ifndef STRUCT_LIST
#define STRUCT_LIST

#include "add_func.h"

struct ListNode {

    int curr_element;
    int phys_index;
    int next_index;
    int prev_index;

};

struct List {

    struct ListNode* list_node;
    size_t capacity;
    int free_data;

};

typedef struct List List;

#endif
