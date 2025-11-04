#ifndef GRAPHICAL_DEBUGGER
#define GRAPHICAL_DEBUGGER

#include "struct_list.h"
#include "add_func.h"
#include "list_private.h"

#define SIZE_NAME_PNG 100

void GraphicalDumpList(List* list, const char* file, const int line);
void CreateDotFile(List* list);
bool CreateNamePng(char* file_name_dot, char* png_file);
void CreateAndOpenHtmlFile(char* png_file, List* list,
                           const char* file, const int line);

#endif
