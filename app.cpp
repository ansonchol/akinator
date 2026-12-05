#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>

#include "struct.h"
#include "app.h"
#include "node_ops.h"
#include "file_io.h"
#include "graphviz.h"
#include "verify.h"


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

// Чтение строки; возвращает 0 при EOF, иначе 1
void ReadLine(char* buffer, int size, const char* prompt)
{
    if (prompt != NULL)
        printf("%s", prompt);

    if (fgets(buffer, size, stdin) == NULL)
    {
        buffer[0] = '\0';
        return;
    }

    // Убираем '\n' и '\r'
    size_t len = strlen(buffer);
    while (len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r'))
    {
        buffer[len - 1] = '\0';
        len--;
    }

    // Если ввод был длиннее буфера - сброс
    if (len == (size_t)(size - 1) && buffer[len - 1] != '\n')
    {
        int c = 0;
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
}

// Строгий 0/1
int ReadYesNo(const char* prompt)
{
    char buffer[16] = {};

    while (1)
    {
        ReadLine(buffer, sizeof(buffer), prompt);

        if (strcmp(buffer, "0") == 0)
            return 0;
        if (strcmp(buffer, "1") == 0)
            return 1;

        printf("  Ошибка: введите ровно 0 или 1\n");
    }
}

// Строгий выбор из диапазона
int ReadChoice(const char* prompt, int min, int max)
{
    char buffer[16] = {};

    while (1)
    {
        ReadLine(buffer, sizeof(buffer), prompt);

        // Проверяем, что вся строка — цифры
        int all_digits = 1;
        int len = (int)strlen(buffer);
        if (len == 0)
            all_digits = 0;

        for (int i = 0; i < len; i++)
        {
            if (!isdigit((unsigned char)buffer[i]))
            {
                all_digits = 0;
                break;
            }
        }

        if (!all_digits)
        {
            printf("  Ошибка: введите число от %d до %d\n", min, max);
            continue;
        }

        int value = atoi(buffer);
        if (value < min || value > max)
        {
            printf("  Ошибка: введите число от %d до %d\n", min, max);
            continue;
        }

        return value;
    }
}

// --- Прочее без изменений ---

void CreateDefaultTree(GameTree* tree)
{
    tree->root = CreateNode(CopyString("Это млекопитающее?"), NULL, tree);
    if (tree->root == NULL)
        return;

    tree->root->yes_branch = CreateNode(CopyString("Собака"), tree->root, tree);
    tree->root->no_branch  = CreateNode(CopyString("Крокодил"), tree->root, tree);
}

void PrintMainMenu()
{
    printf("\n");
    printf("+----------------------------------+\n");
    printf("|     УГАДАЙ ЖИВОТНОЕ              |\n");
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
        if (*dump_file == NULL)
            *dump_file = OpenDumpFile();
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
        // 1. Проверяем
        VerifyResult result = VerifyTree(tree);

        // 2. Отчёт в консоль
        PrintVerifyReport(tree, result);

        // 3. Если ошибка — дамп с подсветкой проблемного узла
        if (result.code != STATUS_OK)
        {
            printf("\n  Создаю дамп с подсветкой ошибки...\n");

            if (*dump_file == NULL)
                *dump_file = OpenDumpFile();

            DumpTree(*dump_file, tree, result.bad_node);
            fflush(*dump_file);

            printf("  Откройте %s, чтобы увидеть подсветку.\n", HTML_FILE);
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

    if (dump_file != NULL)
        CloseDumpFile(dump_file);
}
