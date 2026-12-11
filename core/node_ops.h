#ifndef GUESS_ANIMAL_NODE_OPS_H
#define GUESS_ANIMAL_NODE_OPS_H

#include "core/struct.h"

// Базовые операции с памятью
TreeNode* CreateNode(Data_t text, TreeNode* parent, GameTree* tree);
void      FreeTree(TreeNode* node);
Data_t    DuplicateString(const char* src);

// Игровая логика
void      PlayGame(GameTree* tree);
void      AddAnswer(TreeNode* leaf, GameTree* tree);
void      ShowStats(GameTree* tree);

// Вспомогательные функции игры
TreeNode* AskQuestions(TreeNode* start);
int       AskFinalAnswer(TreeNode* leaf);
char*     AskNewAnimal();
char*     AskNewQuestion(TreeNode* leaf, const char* new_animal);
void      ReplaceLeafWithQuestion(TreeNode* leaf, char* animal, char* question, GameTree* tree);
void      HandleWrongGuess(TreeNode* leaf, GameTree* tree);

// Проверка связи узла с корнем
Status    CheckTree(GameTree* tree, TreeNode* node);

#endif
