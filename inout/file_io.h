#ifndef GUESS_ANIMAL_FILE_IO_H
#define GUESS_ANIMAL_FILE_IO_H

#include "core/struct.h"

size_t get_file_size(const char* file_name);
char*     ReadFileToBuffer(const char* path, long* out_size);
TreeNode* ReadNodeRec(const char** cursor, TreeNode* parent, GameTree* tree);

const char* SkipWhitespace(const char* p);

TreeNode* LoadTree(const char* path, GameTree* tree);
void      SaveTree(FILE* file, TreeNode* node);
void      SaveTreeToFile(const char* path, GameTree* tree);

#endif
