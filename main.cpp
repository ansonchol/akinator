#include <stdio.h>
#include <stdlib.h>

#include "struct.h"
#include "app.h"
#include "node_ops.h"
#include "file_io.h"
#include "graphviz.h"

int main(int argc, char* argv[])
{
    SetupConsole();

    if (argc < 2)
    {
        printf("Использование: %s <файл-дерева>\n", argv[0]);
        return 1;
    }

    const char* tree_path = argv[1];

    GameTree tree = {};
    tree.root = LoadTree(tree_path, &tree);

    if (tree.root == NULL)
    {
        printf("Не удалось загрузить '%s'. Создаю стандартное дерево.\n", tree_path);
        CreateDefaultTree(&tree);
    }

    FILE* dump_file = OpenDumpFile();
    RunApplication(&tree, tree_path, dump_file);

    FreeTree(tree.root);
    return 0;
}
