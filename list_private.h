#ifndef LIST_PRIVATE
#define LIST_PRIVATE

#include <stdbool.h>
#include "add_func.h"
#include "struct_list.h"


typedef struct ListParametrs ListParametrs;

ErrorType ListInit(ListParametrs* list_par, const int size_list);
void ListDestroy(ListParametrs* list_par, ErrorType* error);
ErrorType ListVerify(ListParametrs* list_par);
void DumpList(ListParametrs* list_par, const char* file, const int line);

#endif
