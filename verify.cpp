#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "struct.h"
#include "verify.h"

// ---------------------------------------------------------------
// Вспомогательные структуры для сбора ошибок и посещённых узлов
// ---------------------------------------------------------------

// Максимальное число узлов, которое отслеживаем (можно увеличить)
#define MAX_TRACKED_NODES 1024

struct VisitTable {
    TreeNode* nodes[MAX_TRACKED_NODES];
    int       count;
};

// Возвращает 1, если узел уже был в таблице
int AlreadyVisited(struct VisitTable* table, TreeNode* node)
{
    for (int i = 0; i < table->count; i++)
    {
        if (table->nodes[i] == node)
            return 1;
    }
    return 0;
}

// Добавляет узел; возвращает 1 при успехе
int AddVisited(struct VisitTable* table, TreeNode* node)
{
    if (table->count >= MAX_TRACKED_NODES)
        return 0;
    table->nodes[table->count] = node;
    table->count++;
    return 1;
}

// ---------------------------------------------------------------
// Описание ошибок
const char* StatusToString(Status code)
{
    if (code == STATUS_OK)              return "OK";
    if (code == STATUS_NULL_TREE)       return "Дерево == NULL";
    if (code == STATUS_NULL_ROOT)       return "Корень == NULL";
    if (code == STATUS_BAD_COUNTER)     return "Отрицательный счётчик узлов/дампов";
    if (code == STATUS_NULL_NODE)       return "Узел == NULL внутри обхода";
    if (code == STATUS_BAD_ID)          return "Некорректный или повторяющийся id";
    if (code == STATUS_BAD_TEXT)        return "Пустой текст узла";
    if (code == STATUS_BAD_PARENT)      return "Неверный указатель parent";
    if (code == STATUS_BROKEN_LINK)     return "Узел не связан с корнем";
    if (code == STATUS_CYCLE)           return "Обнаружен цикл в дереве";
    if (code == STATUS_LEAF_ONE_CHILD)  return "У листа один ребёнок (должно быть 0 или 2)";
    if (code == STATUS_BAD_CHILD_PARENT)return "Ребёнок не ссылается на этого родителя";
    if (code == STATUS_DUPLICATE_NODE)  return "Один и тот же узел встретился дважды";
    return "Неизвестная ошибка";
}

// Рекурсивная проверка узла
int CheckNodeRec(TreeNode* node, TreeNode* expected_parent,
                 struct VisitTable* visited,
                 VerifyResult* result,
                 int* checked_count)
{
    if (node == NULL)
    {
        return 0;
    }

    (*checked_count)++;

    // 1. Дубликат указателя = цикл или общий узел
    if (AlreadyVisited(visited, node))
    {
        if (result->code == STATUS_OK)
        {
            result->code     = STATUS_CYCLE;
            result->bad_node = node;
            result->bad_id   = node->id;
        }
        return 1;
    }
    AddVisited(visited, node);

    // 2. id
    if (node->id <= 0)
    {
        if (result->code == STATUS_OK)
        {
            result->code     = STATUS_BAD_ID;
            result->bad_node = node;
            result->bad_id   = node->id;
        }
    }

    // 3. text
    if (node->text == NULL || node->text[0] == '\0')
    {
        if (result->code == STATUS_OK)
        {
            result->code     = STATUS_BAD_TEXT;
            result->bad_node = node;
            result->bad_id   = node->id;
        }
    }

    // 4. parent
    if (node->parent != expected_parent)
    {
        if (result->code == STATUS_OK)
        {
            result->code     = STATUS_BAD_PARENT;
            result->bad_node = node;
            result->bad_id   = node->id;
        }
    }

    // 5. У листа не должно быть только одного ребёнка
    int has_yes = (node->yes_branch != NULL);
    int has_no  = (node->no_branch  != NULL);
    if (has_yes != has_no)
    {
        if (result->code == STATUS_OK)
        {
            result->code     = STATUS_LEAF_ONE_CHILD;
            result->bad_node = node;
            result->bad_id   = node->id;
        }
    }

    // 6. Проверка, что дети ссылаются на этого родителя
    if (has_yes && node->yes_branch->parent != node)
    {
        if (result->code == STATUS_OK)
        {
            result->code     = STATUS_BAD_CHILD_PARENT;
            result->bad_node = node;
            result->bad_id   = node->id;
        }
    }
    if (has_no && node->no_branch->parent != node)
    {
        if (result->code == STATUS_OK)
        {
            result->code     = STATUS_BAD_CHILD_PARENT;
            result->bad_node = node;
            result->bad_id   = node->id;
        }
    }

    // 7. Рекурсия
    int left_bad  = CheckNodeRec(node->yes_branch, node, visited, result, checked_count);
    int right_bad = CheckNodeRec(node->no_branch,  node, visited, result, checked_count);

    if (left_bad || right_bad)
        return 1;
    return 0;
}

// Полная проверка дерева
VerifyResult VerifyTree(GameTree* tree)
{
    VerifyResult result = {};
    result.code     = STATUS_OK;
    result.bad_node = NULL;
    result.bad_id   = 0;

    if (tree == NULL)
    {
        result.code = STATUS_NULL_TREE;
        return result;
    }
    if (tree->root == NULL)
    {
        result.code = STATUS_NULL_ROOT;
        return result;
    }
    if (tree->nodes_count < 0 || tree->dumps_count < 0)
    {
        result.code = STATUS_BAD_COUNTER;
        return result;
    }

    struct VisitTable visited = {};
    int checked_count = 0;

    // Корень: parent должен быть NULL
    CheckNodeRec(tree->root, NULL, &visited, &result, &checked_count);

    // Сверяем счётчик
    if (result.code == STATUS_OK && checked_count != tree->nodes_count)
    {
        result.code     = STATUS_BAD_COUNTER;
        result.bad_node = tree->root;
        result.bad_id   = tree->root->id;
        printf("[ВЕРИФИКАТОР] Проверено %d узлов, а счётчик говорит %d\n",
               checked_count, tree->nodes_count);
    }

    return result;
}

// Отчёт в консоль
void PrintVerifyReport(GameTree* tree, VerifyResult result)
{
    printf("\n  ============ ВЕРИФИКАТОР ============\n");

    if (result.code == STATUS_OK)
    {
        printf("  Дерево в порядке.\n");
        printf("  Узлов проверено: %d\n", tree->nodes_count);
        printf("  =====================================\n");
        return;
    }

    printf("  ОШИБКА: %s\n", StatusToString(result.code));

    if (result.bad_node != NULL)
    {
        printf("  Проблемный узел: id=%d\n", result.bad_id);
        if (result.bad_node->text != NULL)
            printf("  Текст узла    : \"%s\"\n", result.bad_node->text);

        // Показать родителя
        if (result.bad_node->parent != NULL)
        {
            printf("  Родитель      : id=%d", result.bad_node->parent->id);
            if (result.bad_node->parent->text != NULL)
                printf(" (\"%s\")", result.bad_node->parent->text);
            printf("\n");
        }
        else
        {
            printf("  Родитель      : NULL\n");
        }
    }
    else
    {
        printf("  Проблемный узел не определён (структура дерева)\n");
    }

    printf("  =====================================\n");
}
