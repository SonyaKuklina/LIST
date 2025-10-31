#ifndef DELETE_FROM_LIST
#define DELETE_FROM_LIST

#include "../struct_list.h"
#include "../add_func.h"
#include <stdbool.h>

typedef struct ListParametrs ListParametrs;

void DeleteFromBegin(ListParametrs* list_par, ErrorType* error, int pos);
void DeleteFromEnd(ListParametrs* list_par, ErrorType* error, int pos);
bool DeleteFromEdges(ListParametrs* list_par, ErrorType* error, int pos);
void DeleteFromCenter(ListParametrs* list_par, ErrorType* error, int pos);
void UpdateFreeDataAfterDelete(ListParametrs* list_par, ErrorType* error, int pos);

#endif
