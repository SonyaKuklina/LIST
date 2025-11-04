#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>

#include "graphical_debugger.h"

void GraphicalDumpList(List* list, const char* file, const int line) {

    assert(list != NULL);
    assert(file != NULL);

    CreateDotFile(list);

    char* file_name_dot = "debug.dot";
    char file_name_png[SIZE_NAME_PNG];
    char* png_file = file_name_png;
    if (CreateNamePng(file_name_dot, png_file)) {
        CreateAndOpenHtmlFile(png_file, list, file, line);
    }

}

void CreateDotFile(List* list) {

    assert(list != NULL);

    FILE* file_dot = fopen("debug.dot", "w");
    fprintf(file_dot, "digraph G {\n");
    fprintf(file_dot, "    bgcolor = \"darkslategray\";\n");
    fprintf(file_dot, "    rankdir = TB;\n");
    fprintf(file_dot, "    nodesep = 0.5;\n");
    fprintf(file_dot, "    ranksep = 2.0;\n");
    fprintf(file_dot, "    splines = ortho;\n");
    fprintf(file_dot, "    node [style = \"filled\", shape = record,\n");
    fprintf(file_dot, "         fillcolor = darkorchid, color = black,\n");
    fprintf(file_dot, "         width = 0.4, height = 0.4];\n");
    fprintf(file_dot, "{\n");
    fprintf(file_dot, "    rank = min;\n");
    fprintf(file_dot, "    HEAD [label = \"HEAD\", shape = plaintext, fillcolor = darkgoldenrod1];\n");
    fprintf(file_dot, "    FREE_DATA [label = \"FREE_DATA\", shape = plaintext, fillcolor = darkgoldenrod1];\n");
    fprintf(file_dot, "    TAIL [label = \"TAIL\", shape = plaintext, fillcolor = darkgoldenrod1];\n");
    fprintf(file_dot, "}\n");
    fprintf(file_dot, "{\n");
    fprintf(file_dot, "    rank = same;\n");

    size_t size_list = (list -> capacity);
    for (int index = 0; index < size_list; index++) {

        fprintf(file_dot, "node%d  [label = \"{<el> curr_element: %d | <phys> phys_index: %d} | {<next> next_index: %d | <prev> prev_index: %d}\"];\n",
                index, list -> list_node[index].curr_element, list -> list_node[index].phys_index, list -> list_node[index].next_index, list -> list_node[index].prev_index);

    }

    fprintf(file_dot, "}\n");

    for (int index = 0; index < size_list - 1; index++) {

        fprintf(file_dot, "node%d -> node%d [style = invis];\n", index, index + 1);

    }

    fprintf(file_dot, "HEAD -> node%d [style = dashed, color = azure4];\n", list -> list_node[0].next_index);
    fprintf(file_dot, "TAIL -> node%d [style = dashed, color = azure4];\n", list -> list_node[0].prev_index);
    fprintf(file_dot, "FREE_DATA -> node%d [style = dashed, color = azure4];\n", list -> free_data);

    //обработка 0 элемента и tail (другой цвет стрелочек)
    if (list -> list_node[list -> list_node[0].prev_index].next_index == 0)
        fprintf(file_dot, "node0 -> node%d [color = cadetblue2, dir = both, constraint = false];\n",
                list -> list_node[0].prev_index);
    else
        fprintf(file_dot, "node0 -> node%d [color = crimson, dir = both, constraint = false];\n",
                list -> list_node[0].prev_index);

    //обработка 0 элемента и head (другой цвет стрелочек)

    if (list -> list_node[list -> list_node[0].next_index].prev_index == 0)
        fprintf(file_dot, "node0 -> node%d [color = cadetblue2, dir = both, constraint = false];\n",
                list -> list_node[0].next_index);
    else
        fprintf(file_dot, "node0 -> node%d [color = crimson, dir = both, constraint = false];\n",
                list -> list_node[0].next_index);

    for (int index = 1; index < size_list; index++) {

        if (index == list -> list_node[0].prev_index) continue;

        if (list -> list_node[index].prev_index == -1)
            fprintf(file_dot, "node%d -> node%d [color = darkgoldenrod2, constraint = false];\n",
                    index, list -> list_node[index].next_index);

        else if (index == list -> list_node[list -> list_node[index].next_index].prev_index)
            fprintf(file_dot, "node%d -> node%d [color = azure4, dir = both, constraint = false];\n",
                    index, list -> list_node[index].next_index);
        else if (list -> list_node[index].prev_index != -1)
            fprintf(file_dot, "node%d -> node%d [color = crimson, constraint = false];\n",
                    index, list -> list_node[index].next_index);
    }

    fprintf(file_dot, "}");
    fclose(file_dot);

}

bool CreateNamePng(char* file_name_dot, char* png_file) {

    assert(file_name_dot != NULL);
    assert(png_file      != NULL);

    char* file_name = strchr(file_name_dot, '.');

    if (file_name == NULL) return false;

    long int len_file_name = file_name - file_name_dot;
    png_file = strncpy(png_file, file_name_dot, len_file_name);
    *(png_file + len_file_name) = '\0';
    png_file = strcat(png_file, ".png");

    char command[100];
    snprintf(command, sizeof(command), "dot -Tpng %s -o %s", file_name_dot, png_file);
    if (system(command) == 0) return true;
    return false;

}

void CreateAndOpenHtmlFile(char* png_file, List* list,
                           const char* file, const int line) {

    assert(png_file != NULL);
    assert(list     != NULL);
    assert(file     != NULL);

    FILE* file_html = fopen("debug.html", "w");

    assert(file_html != NULL);

    fprintf(file_html, "<!DOCTYPE html>\n");
    fprintf(file_html, "<body>\n");
    fprintf(file_html, "<h3>LIST</h3>\n");

    fprintf(file_html, "<p>DumpList called from: %s %d</p>\n", file, line);

    fprintf(file_html, "<p>list_elements: ");

    size_t size_list = list -> capacity;
    for (int index = 0; index < size_list; index++)
        fprintf(file_html, "%d ", list -> list_node[index].curr_element);
    fprintf(file_html, "</p>\n");

    fprintf(file_html, "<p>phys_index: ");

    for (int index = 0; index < size_list; index++)
        fprintf(file_html, "%d ", list -> list_node[index].phys_index);
    fprintf(file_html, "</p>\n");

    fprintf(file_html, "<p>next_index: ");
    for (int index = 0; index < size_list; index++)
        fprintf(file_html, "%d ", list -> list_node[index].next_index);
    fprintf(file_html, "</p>\n");

    fprintf(file_html, "<p>prev_index: ");
    for (int index = 0; index < size_list; index++)
        fprintf(file_html, "%d ", list -> list_node[index].prev_index);
    fprintf(file_html, "</p>\n");

    fprintf(file_html, "<img src = \"%s\">\n", png_file);

    fprintf(file_html, "</body>\n");
    fprintf(file_html, "</html>\n");

    fclose(file_html);

    system("explorer debug.html");

}
