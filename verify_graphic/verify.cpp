#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "core/struct.h"
#include "verify_graphic/verify.h"

int AlreadyVisited(struct VisitTable* table, TreeNode* node)
{
    for (int i = 0; i < table->count; i++)
        if (table->nodes[i] == node) return 1;
    return 0;
}

int AddVisited(struct VisitTable* table, TreeNode* node)
{
    if (table->count >= MAX_VISITED) return 0;
    table->nodes[table->count] = node;
    table->count++;
    return 1;
}

const char* StatusToString(Status code)
{
    if (code == STATUS_OK)               return "OK";
    if (code == STATUS_NULL_TREE)        return "Дерево == NULL";
    if (code == STATUS_NULL_ROOT)        return "Корень == NULL";
    if (code == STATUS_BAD_COUNTER)      return "Отрицательный счётчик узлов/дампов";
    if (code == STATUS_NULL_NODE)        return "Узел == NULL внутри обхода";
    if (code == STATUS_BAD_ID)           return "Некорректный или повторяющийся id";
    if (code == STATUS_BAD_TEXT)         return "Пустой текст узла";
    if (code == STATUS_BAD_PARENT)       return "Неверный указатель parent";
    if (code == STATUS_BROKEN_LINK)      return "Узел не связан с корнем";
    if (code == STATUS_CYCLE)            return "Обнаружен цикл в дереве";
    if (code == STATUS_LEAF_ONE_CHILD)   return "У листа один ребёнок";
    if (code == STATUS_BAD_CHILD_PARENT) return "Ребёнок не ссылается на этого родителя";
    if (code == STATUS_DUPLICATE_NODE)   return "Один и тот же узел встретился дважды";
    return "Неизвестная ошибка";
}

int CheckNodeRec(TreeNode* node, TreeNode* expected_parent,
                        struct VisitTable* visited,
                        VerifyResult* result,
                        int* checked_count)
{
    if (node == NULL) return 0;
    (*checked_count)++;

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

    if (node->id <= 0)
    {
        if (result->code == STATUS_OK)
        {
            result->code     = STATUS_BAD_ID;
            result->bad_node = node;
            result->bad_id   = node->id;
        }
    }

    if (node->text == NULL || node->text[0] == '\0')
    {
        if (result->code == STATUS_OK)
        {
            result->code     = STATUS_BAD_TEXT;
            result->bad_node = node;
            result->bad_id   = node->id;
        }
    }

    if (node->parent != expected_parent)
    {
        if (result->code == STATUS_OK)
        {
            result->code     = STATUS_BAD_PARENT;
            result->bad_node = node;
            result->bad_id   = node->id;
        }
    }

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

    int left_bad  = CheckNodeRec(node->yes_branch, node, visited, result, checked_count);
    int right_bad = CheckNodeRec(node->no_branch,  node, visited, result, checked_count);

    if (left_bad || right_bad) return 1;
    return 0;
}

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

    CheckNodeRec(tree->root, NULL, &visited, &result, &checked_count);

    if (result.code == STATUS_OK && checked_count != tree->nodes_count)
    {
        result.code     = STATUS_BAD_COUNTER;
        result.bad_node = tree->root;
        result.bad_id   = tree->root->id;
        fprintf(stderr, "[ВЕРИФИКАТОР] Проверено %d узлов, а счётчик говорит %d\n",
                checked_count, tree->nodes_count);
    }
    return result;
}

void PrintVerifyReportToConsole(GameTree* tree, VerifyResult result)
{
    FILE* out = stderr;

    fprintf(out, "\n  ============ ВЕРИФИКАТОР ============\n");

    if (result.code == STATUS_OK)
    {
        fprintf(out, "  Дерево в порядке.\n");
        fprintf(out, "  Узлов проверено: %d\n", tree->nodes_count);
        fprintf(out, "  =====================================\n");
        return;
    }

    fprintf(out, "  ОШИБКА: %s\n", StatusToString(result.code));

    if (result.bad_node != NULL)
    {
        fprintf(out, "  Проблемный узел: id=%d\n", result.bad_id);
        if (result.bad_node->text != NULL)
            fprintf(out, "  Текст узла    : \"%s\"\n", result.bad_node->text);

        if (result.bad_node->parent != NULL)
        {
            fprintf(out, "  Родитель      : id=%d", result.bad_node->parent->id);
            if (result.bad_node->parent->text != NULL)
                fprintf(out, " (\"%s\")", result.bad_node->parent->text);
            fprintf(out, "\n");
        }
        else
        {
            fprintf(out, "  Родитель      : NULL\n");
        }
    }
    else
    {
        fprintf(out, "  Проблемный узел не определён\n");
    }

    fprintf(out, "  =====================================\n");
}

void PrintVerifyReportToFile(FILE* html, GameTree* tree, VerifyResult result)
{
    if (html == NULL) return;

    if (result.code == STATUS_OK)
    {
        fprintf(html,
            "<div style=\"color:#4cd964; padding:8px;\">"
            "Верификация: OK (%d узлов)</div>\n",
            tree->nodes_count);
        return;
    }

    fprintf(html,
        "<div style=\"color:#ff4d4d; padding:8px; border:1px solid #ff4d4d;"
        " border-radius:6px; margin-bottom:12px;\">\n"
        "<b>Ошибка:</b> %s<br>\n",
        StatusToString(result.code));

    if (result.bad_node != NULL)
    {
        fprintf(html, "<b>Узел:</b> id=%d, текст=\"%s\"<br>\n",
                result.bad_id, result.bad_node->text);
        if (result.bad_node->parent != NULL)
            fprintf(html, "<b>Родитель:</b> id=%d<br>\n",
                    result.bad_node->parent->id);
    }
    fprintf(html, "</div>\n");
}
