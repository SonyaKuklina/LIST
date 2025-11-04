#ifndef LIST_OPERATIONS
#define LIST_OPERATIONS

#include "struct_list.h"
#include "add_func.h"

enum ProgramReturn InsertAfter(int element, int pos, struct List* list);
enum ProgramReturn InsertBefore(int element, int pos, struct List* list);
enum ProgramReturn Delete(int pos, struct List* list);


#endif
