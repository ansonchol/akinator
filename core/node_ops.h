#ifndef GUESS_ANIMAL_NODE_OPS_H
#define GUESS_ANIMAL_NODE_OPS_H

#include "core/struct.h"

TreeNode* CreateNode(Data_t text, TreeNode* parent, GameTree* tree);
void      FreeTree(TreeNode* node);

void      PlayGame(GameTree* tree);
void      AddAnswer(TreeNode* leaf, GameTree* tree);
void      ShowStats(GameTree* tree);

Status    CheckTree(GameTree* tree, TreeNode* node);
Data_t    DuplicateString(const char* src);

#endif
