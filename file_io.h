#ifndef GUESS_ANIMAL_FILE_IO_H
#define GUESS_ANIMAL_FILE_IO_H

#include <stdio.h>
#include "struct.h"

TreeNode* LoadTree(const char* path, GameTree* tree);
void      SaveTree(FILE* file, TreeNode* node);
void      SaveTreeToFile(const char* path, GameTree* tree);

#endif
