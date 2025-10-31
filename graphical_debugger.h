#ifndef GRAPHICAL_DEBUGGER
#define GRAPHICAL_DEBUGGER

#include "struct_list.h"
#include "add_func.h"
#include "list_private.h"

void GraphDump(ListParametrs* list_par, const char* file, const int line);
bool CreateGraphPng(char* file_name_dot, char* png_file);
void CreateAndOpenHtmlFile(char* png_file, ListParametrs* list_par,
                           const char* file, const int line);

#endif
