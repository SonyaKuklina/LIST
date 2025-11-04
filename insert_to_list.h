#ifndef INSERT_TO_LIST
#define INSERT_TO_LIST

#include "../struct_list.h"
#include "../add_func.h"
#include <stdbool.h>

typedef struct List List;

enum ProgramReturn PushFront(int element, struct List* list);
enum ProgramReturn PushBack(int element, struct List* list);

#endif
