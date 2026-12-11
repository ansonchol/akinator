#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "core/struct.h"
#include "core/node_ops.h"
#include "inout/file_io.h"
#include "user_interface/app.h"

#if defined(_MSC_VER)
    #define SAFE_STRDUP _strdup
#else
    #define SAFE_STRDUP strdup
#endif

Data_t DuplicateString(const char* src)
{
    if (src == NULL) return NULL;
    return SAFE_STRDUP(src);
}

TreeNode* CreateNode(Data_t text, TreeNode* parent, GameTree* tree)
{
    TreeNode* node = (TreeNode*)calloc(1, sizeof(TreeNode));
    if (node == NULL)
    {
        fprintf(stderr, "[ОШИБКА] calloc вернул NULL в %s:%d\n", __FILE__, __LINE__);
        return NULL;
    }
    node->text        = text;
    node->parent      = parent;
    tree->nodes_count = tree->nodes_count + 1;
    node->id          = tree->nodes_count;
    return node;
}

void FreeTree(TreeNode* node)
{
    if (node == NULL) return;
    FreeTree(node->yes_branch);
    FreeTree(node->no_branch);
    free((void*)node->text);
    free(node);
}

TreeNode* AskQuestions(TreeNode* start)
{
    TreeNode* current = start;
    while (current->yes_branch != NULL && current->no_branch != NULL)
    {
        printf("\n  %s\n", current->text);
        int answer = ReadYesNo("  [1 - да / 0 - нет] > ");
        if (answer == 1)
            current = current->yes_branch;
        else
            current = current->no_branch;
    }
    return current;
}

int AskFinalAnswer(TreeNode* leaf)
{
    printf("\n  Это %s?\n", leaf->text);
    return ReadYesNo("  [1 - да / 0 - нет] > ");
}

char* AskNewAnimal()
{
    char buffer[256] = {};
    ReadLine(buffer, sizeof(buffer), "\n  Кого/что вы загадали? > ");
    if (buffer[0] == '\0')
    {
        printf("  Пустой ввод, отмена\n");
        return NULL;
    }
    return (char*)DuplicateString(buffer);
}

char* AskNewQuestion(TreeNode* leaf, const char* new_animal)
{
    printf("  Чем \"%s\" отличается от \"%s\"?\n", new_animal, leaf->text);
    printf("  (введите вопрос, на который для \"%s\" ответ ДА)\n", new_animal);

    char question[256] = {};
    ReadLine(question, sizeof(question), "  > ");
    if (question[0] == '\0') return NULL;

    size_t qlen = strlen(question);
    if (qlen < 254 && question[qlen - 1] != '?')
    {
        question[qlen]     = '?';
        question[qlen + 1] = '\0';
    }
    return (char*)DuplicateString(question);
}

void ReplaceLeafWithQuestion(TreeNode* leaf, char* animal, char* question, GameTree* tree)
{
    leaf->yes_branch = CreateNode(animal, leaf, tree);
    if (CheckTree(tree, leaf->yes_branch) != STATUS_OK) return;

    leaf->no_branch = CreateNode(leaf->text, leaf, tree);
    if (CheckTree(tree, leaf->no_branch) != STATUS_OK) return;

    leaf->no_branch->text = DuplicateString(leaf->text);

    leaf->text = question;
    printf("\n  Запомнил! Теперь я знаю больше.\n");
}

void HandleWrongGuess(TreeNode* leaf, GameTree* tree)
{
    char* animal = AskNewAnimal();
    if (animal == NULL) return;

    char* question = AskNewQuestion(leaf, animal);
    if (question == NULL)
    {
        free(animal);
        return;
    }

    ReplaceLeafWithQuestion(leaf, animal, question, tree);
}

void PlayGame(GameTree* tree)
{
    if (tree == NULL || tree->root == NULL)
    {
        printf("[ОШИБКА] Дерево пустое\n");
        return;
    }

    TreeNode* leaf = AskQuestions(tree->root);
    if (AskFinalAnswer(leaf) == 1)
    {
        printf("\n  Угадал! Сыграем ещё раз?\n");
        return;
    }

    HandleWrongGuess(leaf, tree);
}

void AddAnswer(TreeNode* leaf, GameTree* tree)
{
    HandleWrongGuess(leaf, tree);
}

void ShowStats(GameTree* tree)
{
    if (tree == NULL) return;
    printf("\n  === Статистика ===\n");
    printf("  Узлов в дереве : %d\n", tree->nodes_count);
    printf("  Дампов сделано : %d\n", tree->dumps_count);
    printf("  Корень         : %s\n", tree->root->text);
    printf("  ==================\n");
}

Status CheckTree(GameTree* tree, TreeNode* node)
{
    if (tree == NULL)                 return STATUS_NULL_TREE;
    if (tree->root == NULL)           return STATUS_NULL_ROOT;
    if (tree->nodes_count < 0 ||
        tree->dumps_count < 0)        return STATUS_BAD_COUNTER;
    if (node == NULL)                 return STATUS_NULL_NODE;

    TreeNode* walker = node;
    while (walker->parent != NULL)
        walker = walker->parent;

    if (walker != tree->root)
        return STATUS_BROKEN_LINK;
    return STATUS_OK;
}
