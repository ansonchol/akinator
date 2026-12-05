#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "struct.h"
#include "node_ops.h"
#include "file_io.h"

// Копирование строки в кучу (свой аналог strdup)
Data_t CopyString(const char* src)
{
    if (src == NULL)
        return NULL;

    size_t len = strlen(src) + 1;
    char*  dst = (char*)malloc(len);
    if (dst == NULL)
    {
        printf("[ОШИБКА] Не удалось выделить память\n");
        return NULL;
    }
    memcpy(dst, src, len);
    return dst;
}

// Создание узла
TreeNode* CreateNode(Data_t text, TreeNode* parent, GameTree* tree)
{
    TreeNode* node = (TreeNode*)calloc(1, sizeof(TreeNode));
    if (node == NULL)
    {
        printf("[ОШИБКА] calloc вернул NULL в %s:%d\n", __FILE__, __LINE__);
        return NULL;
    }

    node->text        = text;
    node->parent      = parent;
    tree->nodes_count = tree->nodes_count + 1;
    node->id          = tree->nodes_count;
    return node;
}

// Рекурсивное освобождение памяти
void FreeTree(TreeNode* node)
{
    if (node == NULL)
        return;

    FreeTree(node->yes_branch);
    FreeTree(node->no_branch);

    free((void*)node->text);
    free(node);
}

// Игровой проход
void PlayGame(GameTree* tree)
{
    if (tree == NULL || tree->root == NULL)
    {
        printf("[ОШИБКА] Дерево пустое\n");
        return;
    }

    TreeNode* current = tree->root;
    int       answer  = 0;

    while (current->yes_branch != NULL && current->no_branch != NULL)
    {
        printf("\n  %s\n", current->text);
        printf("  [1 - да / 0 - нет] > ");
        if (scanf("%d", &answer) != 1)
        {
            while (getchar() != '\n');
            printf("  Некорректный ввод, попробуйте снова\n");
            continue;
        }
        while (getchar() != '\n');

        if (answer == 1)
            current = current->yes_branch;
        else
            current = current->no_branch;
    }

    printf("\n  Это %s?\n", current->text);
    printf("  [1 - да / 0 - нет] > ");
    if (scanf("%d", &answer) != 1)
    {
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    if (answer == 1)
    {
        printf("\n  Угадал! Сыграем ещё раз?\n");
        return;
    }

    AddAnswer(current, tree);
}

// Добавление нового ответа
void AddAnswer(TreeNode* leaf, GameTree* tree)
{
    char buffer[256] = {};

    printf("\n  Кого/что вы загадали? > ");
    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        return;
    buffer[strcspn(buffer, "\n")] = '\0';

    char* new_text = (char*)CopyString(buffer);
    if (new_text == NULL)
        return;

    printf("  Чем \"%s\" отличается от \"%s\"?\n", new_text, leaf->text);
    printf("  (введите вопрос, на который для \"%s\" ответ ДА)\n", new_text);

    char question[256] = {};
    printf("  > ");
    if (fgets(question, sizeof(question), stdin) == NULL)
    {
        free(new_text);
        return;
    }
    question[strcspn(question, "\n")] = '\0';

    size_t qlen = strlen(question);
    if (qlen == 0)
    {
        free(new_text);
        return;
    }

    if (question[qlen - 1] != '?')
    {
        question[qlen]     = '?';
        question[qlen + 1] = '\0';
    }

    char* new_question = (char*)CopyString(question);
    if (new_question == NULL)
    {
        free(new_text);
        return;
    }

    // Старый ответ уходит в "нет", новый - в "да"
    leaf->yes_branch = CreateNode(new_text, NULL, tree);
    if (CheckTree(tree, leaf->yes_branch) != STATUS_OK)
        return;

    leaf->no_branch = CreateNode(leaf->text, leaf, tree);
    if (CheckTree(tree, leaf->no_branch) != STATUS_OK)
        return;

    leaf->no_branch->text = CopyString(leaf->text);

    leaf->text = new_question;

    printf("\n  Запомнил! Теперь я знаю больше.\n");
}

// Статистика
void ShowStats(GameTree* tree)
{
    if (tree == NULL)
        return;

    printf("\n  === Статистика ===\n");
    printf("  Узлов в дереве : %d\n", tree->nodes_count);
    printf("  Дампов сделано : %d\n", tree->dumps_count);
    printf("  Корень         : %s\n", tree->root->text);
    printf("  ==================\n");
}

// Проверка целостности
Status CheckTree(GameTree* tree, TreeNode* node)
{
    if (tree == NULL)
    {
        printf("[ПРОВЕРКА] Дерево == NULL\n");
        return STATUS_NULL_TREE;
    }
    if (tree->root == NULL)
    {
        printf("[ПРОВЕРКА] Корень == NULL\n");
        return STATUS_NULL_NODE;
    }
    if (tree->nodes_count < 0 || tree->dumps_count < 0)
    {
        printf("[ПРОВЕРКА] Счётчик < 0\n");
        return STATUS_BAD_COUNTER;
    }
    if (node == NULL)
    {
        printf("[ПРОВЕРКА] Узел == NULL\n");
        return STATUS_NULL_NODE;
    }

    TreeNode* walker = node;
    while (walker->parent != NULL)
        walker = walker->parent;

    if (walker != tree->root)
    {
        printf("[ПРОВЕРКА] Узел не связан с корнем\n");
        return STATUS_BROKEN_LINK;
    }
    return STATUS_OK;
}
