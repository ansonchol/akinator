#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "struct.h"
#include "graphviz.h"

const char* HTML_FILE = "dump.html";
const char* DOT_FILE  = "dump.dot";
const char* SVG_FILE  = "dump.svg";

FILE* OpenDumpFile()
{
    FILE* file = fopen(HTML_FILE, "w");
    if (file == NULL)
    {
        printf("[ДАМП] Не удалось создать %s\n", HTML_FILE);
        return NULL;
    }

    fprintf(file,
        "<!DOCTYPE html>\n"
        "<html lang=\"ru\">\n"
        "<head>\n"
        "\t<meta charset=\"utf-8\">\n"
        "\t<title>Дамп дерева</title>\n"
        "\t<style>\n"
        "\t\tbody { background: #0f1226; color: #e6e9ff;"
        " font-family: 'Segoe UI', Arial, sans-serif; margin: 30px; }\n"
        "\t\th2 { color: #7aa2ff; border-bottom: 2px solid #2a2f55;"
        " padding-bottom: 8px; }\n"
        "\t\th3 { color: #ffd166; }\n"
        "\t\t.err { color: #ff4d4d; font-weight: bold; }\n"
        "\t\t.dump-block { background: #151830; border: 1px solid #2a2f55;"
        " border-radius: 8px; padding: 16px; margin-bottom: 24px; }\n"
        "\t\tsvg { max-width: 100%%; height: auto; }\n"
        "\t\t.meta { color: #8b93b8; font-size: 14px; }\n"
        "\t</style>\n"
        "</head>\n"
        "<body>\n"
        "<h2>Дамп дерева «Угадай животное»</h2>\n");

    return file;
}

void CloseDumpFile(FILE* file)
{
    if (file == NULL)
        return;

    fprintf(file, "</body>\n</html>\n");
    fclose(file);
    OpenInBrowser(HTML_FILE);
}

void OpenInBrowser(const char* path)
{
    char command[256] = {};
    snprintf(command, sizeof(command), "start \"\" \"%s\"", path);
    int rc = system(command);
    if (rc != 0)
        printf("[ДАМП] Не удалось открыть браузер. Откройте вручную: %s\n", path);
}

// --- Рекурсивная запись узла с подсветкой ошибки ---
void WriteDotNode(FILE* dot, TreeNode* node, TreeNode* error_node)
{
    if (node == NULL)
        return;

    int is_error = (node == error_node);

    if (is_error)
    {
        fprintf(dot,
            "  node_%d [shape=box, style=\"rounded,filled\", "
            "fillcolor=\"#5a1010\", color=\"#ff4d4d\", penwidth=3, "
            "fontcolor=\"#ffe6e6\", fontname=\"Arial\", "
            "label=\"%s\\n[ОШИБКА]\"];\n",
            node->id, node->text);
    }
    else
    {
        fprintf(dot,
            "  node_%d [shape=box, style=\"rounded,filled\", "
            "fillcolor=\"#1b1e3a\", color=\"#7aa2ff\", "
            "fontcolor=\"#e6e9ff\", fontname=\"Arial\", "
            "label=\"%s\"];\n",
            node->id, node->text);
    }

    if (node->yes_branch != NULL)
    {
        fprintf(dot,
            "  node_%d -> node_%d [label=\"да\", color=\"#4cd964\"];\n",
            node->id, node->yes_branch->id);
        WriteDotNode(dot, node->yes_branch, error_node);
    }

    if (node->no_branch != NULL)
    {
        fprintf(dot,
            "  node_%d -> node_%d [label=\"нет\", color=\"#ff6b6b\"];\n",
            node->id, node->no_branch->id);
        WriteDotNode(dot, node->no_branch, error_node);
    }
}

// --- Полный дамп ---
void DumpTree(FILE* html, GameTree* tree, TreeNode* dump_error_node)
{
    if (html == NULL || tree == NULL)
        return;

    FILE* dot = fopen(DOT_FILE, "w");
    if (dot == NULL)
    {
        printf("[ДАМП] Не удалось создать %s\n", DOT_FILE);
        return;
    }

    fprintf(dot, "digraph G {\n");
    fprintf(dot, "  bgcolor=\"#0f1226\";\n");
    fprintf(dot, "  node [fontsize=12];\n");
    fprintf(dot, "  edge [fontsize=10];\n");

    WriteDotNode(dot, tree->root, dump_error_node);

    fprintf(dot, "}\n");
    fclose(dot);

    char command[256] = {};
    snprintf(command, sizeof(command),
             "dot -Tsvg %s -o %s", DOT_FILE, SVG_FILE);
    int rc = system(command);

    fprintf(html, "<div class=\"dump-block\">\n");

    if (rc != 0)
    {
        fprintf(html,
            "<h3>Дамп №%d — ОШИБКА</h3>\n"
            "<p>Graphviz (dot) не найден в PATH.</p>\n",
            tree->dumps_count);
        fprintf(html, "</div>\n");
        tree->dumps_count = tree->dumps_count + 1;
        return;
    }

    FILE* svg = fopen(SVG_FILE, "r");
    if (svg == NULL)
    {
        fprintf(html, "<p>SVG не найден.</p>\n</div>\n");
        tree->dumps_count = tree->dumps_count + 1;
        return;
    }

    fseek(svg, 0, SEEK_END);
    long file_size = ftell(svg);
    fseek(svg, 0, SEEK_SET);

    if (file_size <= 0)
    {
        fclose(svg);
        fprintf(html, "<p>SVG пустой.</p>\n</div>\n");
        tree->dumps_count = tree->dumps_count + 1;
        return;
    }

    char* svg_buffer = (char*)malloc(file_size + 1);
    if (svg_buffer == NULL)
    {
        fclose(svg);
        fprintf(html, "<p>Не хватило памяти.</p>\n</div>\n");
        tree->dumps_count = tree->dumps_count + 1;
        return;
    }

    size_t read_bytes = fread(svg_buffer, 1, file_size, svg);
    svg_buffer[read_bytes] = '\0';
    fclose(svg);

    char* svg_start = strstr(svg_buffer, "<svg");
    if (svg_start == NULL)
    {
        free(svg_buffer);
        fprintf(html, "<p>Тег <svg> не найден.</p>\n</div>\n");
        tree->dumps_count = tree->dumps_count + 1;
        return;
    }

    if (dump_error_node != NULL)
    {
        fprintf(html, "<h3>Дамп №%d <span class=\"err\">— ОШИБКА</span></h3>\n",
                tree->dumps_count);
    }
    else
    {
        fprintf(html, "<h3>Дамп №%d</h3>\n", tree->dumps_count);
    }

    fputs(svg_start, html);
    free(svg_buffer);

    fprintf(html,
        "<div class=\"meta\">Узлов в дереве: %d</div>\n"
        "</div>\n",
        tree->nodes_count);

    tree->dumps_count = tree->dumps_count + 1;
    printf("\n  Дамп №%d добавлен в %s\n", tree->dumps_count - 1, HTML_FILE);
}
