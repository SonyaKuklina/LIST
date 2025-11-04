#ifndef LIST_PRIVATE
#define LIST_PRIVATE

#include <stdbool.h>
#include "add_func.h"
#include "struct_list.h"


typedef struct List List;

ErrorType ListInit(List* list, const int size_list);
void ListDestroy(List* list, ErrorType* error);
ErrorType ListVerify(List* list);
void DumpList(List* list, const char* file, const int line);
enum ProgramReturn ReallocList(struct List* list);
ErrorType InitReallocatedList(List* list);

#endif
