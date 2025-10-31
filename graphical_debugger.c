#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>

#include "graphical_debugger.h"

void GraphDump(ListParametrs* list_par, const char* file, const int line) {

    char* file_name_dot = "debug.dot";
    FILE* file_dot = fopen("debug.dot", "w");
    fprintf(file_dot, "digraph G {\n");
    fprintf(file_dot, "    bgcolor = \"darkslategray\";\n");
    fprintf(file_dot, "    rankdir = TB;\n");
    fprintf(file_dot, "    nodesep = 0.5;\n");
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
    for (int index = 0; index < SIZE_LIST; index++) {

        fprintf(file_dot, "node%d  [label = \"<el> curr_element: %d | {<next> next_index: %d | <prev> prev_index: %d}\"];\n",
                index, list_par -> list[index].curr_element, list_par -> list[index].next_index, list_par -> list[index].prev_index);

    }

    fprintf(file_dot, "}\n");

    for (int index = 0; index < SIZE_LIST - 1; index++) {

        fprintf(file_dot, "node%d -> node%d [style = invis];\n", index, index + 1);

    }

    fprintf(file_dot, "HEAD -> node%d [style = dashed, color = azure4];\n", list_par -> list[0].next_index);
    fprintf(file_dot, "TAIL -> node%d [style = dashed, color = azure4];\n", list_par -> list[0].prev_index);
    fprintf(file_dot, "FREE_DATA -> node%d [style = dashed, color = azure4];\n", list_par -> free_data[0]);

    for (int index = 0; index < SIZE_LIST; index++) {

        if (index == list_par -> list[0].next_index) {//если текущий индекс - head

            if (list_par -> list[list_par -> list[index].next_index].prev_index == index) //двустороння стрелка
                fprintf(file_dot, "node%d -> node0 [color = cadetblue2, dir = both, constraint = false];\n",
                        index);
            else
                fprintf(file_dot, "node0 -> node%d [color = crimson, constraint = false];\n",
                        index);

        } else if (index == list_par -> list[0].prev_index) {

            if (list_par -> list[index].next_index == 0) //двустороння стрелка
                fprintf(file_dot, "node%d -> node0 [color = cadetblue2, dir = both, constraint = false];\n",
                        index);
            else
                fprintf(file_dot, "node0 -> node%d [color = crimson, constraint = false];\n",
                        index);

        } else {

            if (index == list_par -> list[list_par -> list[index].next_index].prev_index)
                fprintf(file_dot, "node%d -> node%d [color = azure4, dir = both, constraint = false];\n",
                        index, list_par -> list[index].next_index);
            else
                fprintf(file_dot, "node%d -> node%d [color = crimson, constraint = false];\n",
                        index, list_par -> list[index].next_index);

        }
    }

    fprintf(file_dot, "}");
    fclose(file_dot);

    char file_name_png[100];
    char* png_file = file_name_png;
    if (CreateGraphPng(file_name_dot, png_file)) {
        CreateAndOpenHtmlFile(png_file, list_par, file, line);
    }

}

bool CreateGraphPng(char* file_name_dot, char* png_file) {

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

void CreateAndOpenHtmlFile(char* png_file, ListParametrs* list_par,
                           const char* file, const int line) {

    assert(png_file != NULL);
    assert(list_par != NULL);

    FILE* file_html = fopen("debug.html", "w");

    assert(file_html != NULL);

    fprintf(file_html, "<!DOCTYPE html>\n");
    fprintf(file_html, "<body>\n");
    fprintf(file_html, "<h3>LIST</h3>\n");

    fprintf(file_html, "<p>DumpList called from: %s %d</p>\n", file, line);

    fprintf(file_html, "<p>list_elements: ");
    for (int index = 0; index < SIZE_LIST; index++)
        fprintf(file_html, "%d ", list_par -> list[index].curr_element);
    fprintf(file_html, "</p>\n");

    fprintf(file_html, "<p>next_index: ");
    for (int index = 0; index < SIZE_LIST; index++)
        fprintf(file_html, "%d ", list_par -> list[index].next_index);
    fprintf(file_html, "</p>\n");

    fprintf(file_html, "<p>prev_index: ");
    for (int index = 0; index < SIZE_LIST; index++)
        fprintf(file_html, "%d ", list_par -> list[index].prev_index);
    fprintf(file_html, "</p>\n");

    fprintf(file_html, "<img src = \"%s\">\n", png_file);

    fprintf(file_html, "</body>\n");
    fprintf(file_html, "</html>\n");

    fclose(file_html);

    system("explorer debug.html");

}
