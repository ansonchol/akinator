#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "struct.h"
#include "file_io.h"
#include "node_ops.h"

// Рекурсивное чтение одного узла
TreeNode* ReadNodeRec(FILE* file, TreeNode* parent, GameTree* tree)
{
    int ch = 0;

    // Пропуск
    do { ch = getc(file); } while (ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t');

    if (ch != '(')
        return NULL;

    do { ch = getc(file); } while (ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t');

    if (ch == 'n') // (nil)
    {
        // Дочитываем "nil)"
        getc(file);
        getc(file);
        getc(file);
        return NULL;
    }

    if (ch != '"')
    {
        printf("[ФАЙЛ] Ожидалась кавычка, получено '%c'\n", (char)ch);
        return NULL;
    }

    char buf[256] = {};
    int  idx = 0;
    ch = getc(file);
    while (ch != '"' && ch != EOF)
    {
        if (idx < 255)
            buf[idx++] = (char)ch;
        ch = getc(file);
    }
    buf[idx] = '\0';

    char* text = (char*)CopyString(buf);
    TreeNode* node = CreateNode(text, parent, tree);
    if (node == NULL)
        return NULL;

    node->yes_branch = ReadNodeRec(file, node, tree);
    node->no_branch  = ReadNodeRec(file, node, tree);

    // Закрывающая скобка текущего узла
    do { ch = getc(file); } while (ch != ')' && ch != EOF);

    return node;
}

// Загрузка дерева из файла
TreeNode* LoadTree(const char* path, GameTree* tree)
{
    FILE* file = fopen(path, "r");
    if (file == NULL)
    {
        printf("[ФАЙЛ] Не удалось открыть '%s'\n", path);
        return NULL;
    }

    TreeNode* root = ReadNodeRec(file, NULL, tree);
    fclose(file);
    return root;
}

// Рекурсивная запись
void SaveTree(FILE* file, TreeNode* node)
{
    if (node == NULL)
    {
        fprintf(file, "(nil)");
        return;
    }

    fprintf(file, "(\"%s\"", node->text);
    SaveTree(file, node->yes_branch);
    SaveTree(file, node->no_branch);
    fprintf(file, ")");
}

void SaveTreeToFile(const char* path, GameTree* tree)
{
    FILE* file = fopen(path, "w");
    if (file == NULL)
    {
        printf("[ФАЙЛ] Не удалось открыть '%s' для записи\n", path);
        return;
    }
    SaveTree(file, tree->root);
    fclose(file);
    printf("\n  Дерево сохранено в '%s'\n", path);
}
