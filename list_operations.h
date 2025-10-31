#ifndef LIST_OPERATIONS
#define LIST_OPERATIONS

#include "struct_list.h"
#include "add_func.h"

int InsertToList(int element, int pos, struct ListParametrs* list_par, ErrorType* error);
void DeleteFromList(int pos, struct ListParametrs* list_par, ErrorType* error);


#endif
