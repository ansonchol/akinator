#ifndef GUESS_ANIMAL_VERIFY_H
#define GUESS_ANIMAL_VERIFY_H

#include "struct.h"

struct VerifyResult
{
    Status    code;
    TreeNode* bad_node;
    int       bad_id;
};

// Полная проверка дерева. Печатает отчёт в консоль.
VerifyResult VerifyTree(GameTree* tree);

// описание ошибки
const char* StatusToString(Status code);

void PrintVerifyReport(GameTree* tree, VerifyResult result);

#endif
