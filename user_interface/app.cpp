#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "core/struct.h"
#include "user_interface/app.h"
#include "core/node_ops.h"
#include "inout/file_io.h"
#include "verify_graphic/graphviz.h"
#include "verify_graphic/verify.h"

void SetupConsole()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    system("chcp 65001 > nul");
}

void FlushInput()
{
    int c = 0;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void ReadLine(char* buffer, int size, const char* prompt)
{
    if (prompt != NULL) printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL)
    {
        buffer[0] = '\0';
        return;
    }
    size_t len = strlen(buffer);
    while (len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r'))
    {
        buffer[len - 1] = '\0';
        len--;
    }
    if (len == (size_t)(size - 1) && buffer[len - 1] != '\n')
    {
        int c = 0;
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
}

int ReadYesNo(const char* prompt)
{
    char buffer[16] = {};
    while (1)
    {
        ReadLine(buffer, sizeof(buffer), prompt);
        char* endptr = NULL;
        long value = strtol(buffer, &endptr, 10);
        if (endptr == buffer || *endptr != '\0' || (value != 0 && value != 1))
        {
            printf("  Ошибка: введите ровно 0 или 1\n");
            continue;
        }
        return (int)value;
    }
}

int ReadChoice(const char* prompt, int min, int max)
{
    char buffer[16] = {};
    while (1)
    {
        ReadLine(buffer, sizeof(buffer), prompt);
        char* endptr = NULL;
        long value = strtol(buffer, &endptr, 10);
        if (endptr == buffer || *endptr != '\0' || value < min || value > max)
        {
            printf("  Ошибка: введите число от %d до %d\n", min, max);
            continue;
        }
        return (int)value;
    }
}

void CreateDefaultTree(GameTree* tree)
{
    tree->root = CreateNode(DuplicateString("Это млекопитающее?"), NULL, tree);
    if (tree->root == NULL) return;
    tree->root->yes_branch = CreateNode(DuplicateString("Собака"), tree->root, tree);
    tree->root->no_branch  = CreateNode(DuplicateString("Крокодил"), tree->root, tree);
}

void PrintMainMenu()
{
    printf("\n");
    printf("+----------------------------------+\n");
    printf("|     УГАДАЙ ЖИВОТНОЕ  v1.4        |\n");
    printf("+----------------------------------+\n");
    printf("| 1 - Играть                       |\n");
    printf("| 2 - Сохранить дерево             |\n");
    printf("| 3 - Дамп дерева (Graphviz)       |\n");
    printf("| 4 - Статистика                   |\n");
    printf("| 5 - Проверить дерево             |\n");
    printf("| 0 - Выход                        |\n");
    printf("+----------------------------------+\n");
}

int HandleMenuChoice(int choice, GameTree* tree,
                     const char* tree_path, FILE** dump_file)
{
    if (choice == MENU_EXIT)
    {
        printf("\n  До встречи!\n");
        return 1;
    }
    if (choice == MENU_PLAY)
    {
        PlayGame(tree);
        return 0;
    }
    if (choice == MENU_SAVE)
    {
        SaveTreeToFile(tree_path, tree);
        return 0;
    }
    if (choice == MENU_DUMP)
    {
        if (*dump_file == NULL) *dump_file = OpenDumpFile();
        DumpTree(*dump_file, tree, NULL);
        return 0;
    }
    if (choice == MENU_STATS)
    {
        ShowStats(tree);
        return 0;
    }
    if (choice == MENU_VERIFY)
    {
        VerifyResult result = VerifyTree(tree);
        PrintVerifyReportToConsole(tree, result);

        if (result.code != STATUS_OK)
        {
            printf("\n  Создаю дамп с подсветкой ошибки...\n");
            if (*dump_file == NULL) *dump_file = OpenDumpFile();

            PrintVerifyReportToFile(*dump_file, tree, result);
            DumpTree(*dump_file, tree, result.bad_node);
            fflush(*dump_file);
        }
        else
        {
            if (*dump_file != NULL)
                PrintVerifyReportToFile(*dump_file, tree, result);
        }
        return 0;
    }

    printf("  Нет такого пункта\n");
    return 0;
}

void RunApplication(GameTree* tree, const char* tree_path, FILE* dump_file)
{
    int running = 1;
    while (running)
    {
        PrintMainMenu();
        int choice = ReadChoice("> ", MENU_EXIT, MENU_VERIFY);
        running = !HandleMenuChoice(choice, tree, tree_path, &dump_file);
    }
    if (dump_file != NULL) CloseDumpFile(dump_file);
}
