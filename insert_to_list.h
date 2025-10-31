#ifndef INSERT_TO_LIST
#define INSERT_TO_LIST

#include "../struct_list.h"
#include "../add_func.h"
#include <stdbool.h>

typedef struct ListParametrs ListParametrs;

void InsertAtBegin(ListParametrs* list_par, ErrorType* error, int pos);
void InsertAtEnd(ListParametrs* list_par, ErrorType* error, int pos);
bool InsertAtEdges(ListParametrs* list_par, ErrorType* error, int pos);
void InsertAtCenter(ListParametrs* list_par, ErrorType* error, int pos);
void UpdateFreeDataAfterInsert(ListParametrs* list_par, ErrorType* error);

#endif
