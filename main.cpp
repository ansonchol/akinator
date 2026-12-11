#include <stdio.h>
#include <stdlib.h>

#include "core/struct.h"
#include "user_interface/app.h"
#include "core/node_ops.h"
#include "inout/file_io.h"
#include "verify_graphic/graphviz.h"

int main(int argc, char* argv[])
{
    SetupConsole();

    if (argc < 2)
    {
        printf("Использование: %s <файл-дерева>\n", argv[0]);
        printf("Пример: %s inout/tree.txt\n", argv[0]);
        return 1;
    }

    const char* tree_path = argv[1];

    GameTree tree = {};
    // Путь к файлу дерева теперь передется аргументом (например, inout/tree.txt)
    tree.root = LoadTree(tree_path, &tree);

    if (tree.root == NULL)
    {
        printf("Не удалось загрузить '%s'. Создаю стандартное дерево.\n", tree_path);
        CreateDefaultTree(&tree);
    }

    // Дампы теперь сохраняются в папку dump/
    FILE* dump_file = OpenDumpFile();
    RunApplication(&tree, tree_path, dump_file);

    FreeTree(tree.root);
    return 0;
}
