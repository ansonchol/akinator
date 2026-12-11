#ifndef GUESS_ANIMAL_STRUCT_H
#define GUESS_ANIMAL_STRUCT_H

#define MAX_TEXT_LEN      256
#define MAX_INPUT_LEN      16
#define MAX_COMMAND_LEN   512
#define MAX_VISITED      2048


typedef const char* Data_t;

struct TreeNode
{
    int        id;
    Data_t     text;
    TreeNode*  parent;
    TreeNode*  yes_branch;
    TreeNode*  no_branch;
};

struct GameTree
{
    TreeNode* root;
    int       nodes_count;
    int       dumps_count;
};

enum Status
{
    STATUS_OK = 0,
    STATUS_NULL_TREE,        // передан NULL вместо дерева
    STATUS_NULL_ROOT,        // корень == NULL
    STATUS_BAD_COUNTER,      // отрицательный счётчик
    STATUS_NULL_NODE,        // узел == NULL (внутри обхода)
    STATUS_BAD_ID,           // id <= 0 или дубликат
    STATUS_BAD_TEXT,         // пустой текст
    STATUS_BAD_PARENT,       // parent не совпадает с ожидаемым
    STATUS_BROKEN_LINK,      // узел не связан с корнем
    STATUS_CYCLE,            // обнаружен цикл
    STATUS_LEAF_ONE_CHILD,   // у листа должен быть 0 или 2 детей
    STATUS_BAD_CHILD_PARENT, // ребёнок не ссылается на этого родителя
    STATUS_DUPLICATE_NODE    // один и тот же указатель встретился дважды
};

enum MenuChoice
{
    MENU_EXIT  = 0,
    MENU_PLAY  = 1,
    MENU_SAVE  = 2,
    MENU_DUMP  = 3,
    MENU_STATS = 4,
    MENU_VERIFY = 5
};

#endif
