#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <assert.h>
#include "core/struct.h"
#include "inout/file_io.h"
#include "core/node_ops.h"

size_t get_file_size(const char* file_name)
{
    assert(file_name);

    struct stat st = {};
    if (stat(file_name, &st) != 0)
    {
        printf("Error: cannot stat file %s\n", file_name);
        return 0;
    }
    return (size_t)st.st_size;
}

// --- Чтение файла целиком в буфер  ---
char* ReadFileToBuffer(const char* path, long* out_size)
{
    FILE* f = fopen(path, "rb");
    if (f == NULL)
        return NULL;

    //  размер файла
    size_t size = get_file_size(path);

    if (size < 0)
    {
        fclose(f);
        return NULL;
    }

    char* buf = (char*)calloc(size + 1, sizeof(char));
    if (buf == NULL)
    {
        fclose(f);
        return NULL;
    }

    size_t read_bytes = fread(buf, 1, size, f);
    buf[read_bytes] = '\0';
    fclose(f);

    if (out_size != NULL)
        *out_size = (long)read_bytes;

    return buf;
}

// --- Пропуск пробельных символов ---
const char* SkipWhitespace(const char* p)
{
    while (*p == ' ' || *p == '\n' || *p == '\r' || *p == '\t')
        p++;
    return p;
}

// --- Рекурсивный парсер узла ---
TreeNode* ReadNodeRec(const char** cursor, TreeNode* parent, GameTree* tree)
{
    const char* p = *cursor;
    p = SkipWhitespace(p);

    if (*p != '(')
        return NULL;
    p++;
    p = SkipWhitespace(p);

    if (strncmp(p, "nil", 3) == 0)
    {
        p += 3;
        p = SkipWhitespace(p);
        if (*p == ')')
            p++;
        *cursor = p;
        return NULL;
    }

    if (*p != '"')
    {
        fprintf(stderr, "[ФАЙЛ] Ожидалась кавычка, получено '%c'\n", *p);
        *cursor = p;
        return NULL;
    }
    p++;

    char buf[MAX_TEXT_LEN] = {};
    int idx = 0;
    while (*p != '"' && *p != '\0' && idx < MAX_TEXT_LEN - 1)
    {
        buf[idx++] = *p;
        p++;
    }
    buf[idx] = '\0';

    if (*p == '"')
        p++;

    char* text = (char*)DuplicateString(buf);
    TreeNode* node = CreateNode(text, parent, tree);
    if (node == NULL)
    {
        *cursor = p;
        return NULL;
    }

    // Рекурсивно читаем левую и правую ветви
    *cursor = p;
    node->yes_branch = ReadNodeRec(cursor, node, tree);
    node->no_branch  = ReadNodeRec(cursor, node, tree);

    p = *cursor;
    p = SkipWhitespace(p);
    if (*p == ')')
        p++;
    *cursor = p;

    return node;
}

// --- Загрузка дерева из файла ---
TreeNode* LoadTree(const char* path, GameTree* tree)
{
    long size = 0;
    char* buffer = ReadFileToBuffer(path, &size);
    if (buffer == NULL)
    {
        fprintf(stderr, "[ФАЙЛ] Не удалось открыть '%s'\n", path);
        return NULL;
    }

    const char* cursor = buffer;

    // Запускаем рекурсивный парсинг
    TreeNode* root = ReadNodeRec(&cursor, NULL, tree);
    free(buffer);

    return root;
}

// --- Рекурсивная запись узла в файл ---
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

// --- Сохранение дерева в файл ---
void SaveTreeToFile(const char* path, GameTree* tree)
{
    FILE* file = fopen(path, "w");
    if (file == NULL)
    {
        fprintf(stderr, "[ФАЙЛ] Не удалось открыть '%s' для записи\n", path);
        return;
    }

    SaveTree(file, tree->root);
    fclose(file);

    printf("\n  Дерево сохранено в '%s'\n", path);
}
