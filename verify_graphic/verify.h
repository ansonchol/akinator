#ifndef GUESS_ANIMAL_VERIFY_H
#define GUESS_ANIMAL_VERIFY_H

#include "core/struct.h"

#define MAX_VISITED 2048

struct VerifyResult
{
    Status    code;
    TreeNode* bad_node;
    int       bad_id;
};

struct VisitTable
{
    TreeNode* nodes[MAX_VISITED];
    int       count;
};

int AlreadyVisited(struct VisitTable* table, TreeNode* node);
int AddVisited(struct VisitTable* table, TreeNode* node);
int CheckNodeRec(TreeNode* node, TreeNode* expected_parent,
                        struct VisitTable* visited,
                        VerifyResult* result,
                        int* checked_count);



VerifyResult VerifyTree(GameTree* tree);
const char*  StatusToString(Status code);

void PrintVerifyReportToConsole(GameTree* tree, VerifyResult result);
void PrintVerifyReportToFile(FILE* html, GameTree* tree, VerifyResult result);

#endif
