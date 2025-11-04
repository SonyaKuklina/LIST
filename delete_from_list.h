#ifndef DELETE_FROM_LIST
#define DELETE_FROM_LIST

#include "../struct_list.h"
#include "../add_func.h"
#include <stdbool.h>

typedef struct List List;

enum ProgramReturn PopFront(struct List* list);
enum ProgramReturn PopBack(struct List* list);

#endif
