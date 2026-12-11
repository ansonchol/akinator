#ifndef GUESS_ANIMAL_FILE_IO_H
#define GUESS_ANIMAL_FILE_IO_H

#include "core/struct.h"

// Чтение файла в буфер (вызывающий должен сделать free!)
char*     ReadFileToBuffer(const char* path, long* out_size);

// Парсинг дерева из буфера
TreeNode* ReadNodeRec(const char** cursor, TreeNode* parent, GameTree* tree);

// Загрузка и сохранение
TreeNode* LoadTree(const char* path, GameTree* tree);
void      SaveTree(FILE* file, TreeNode* node);
void      SaveTreeToFile(const char* path, GameTree* tree);

#endif
