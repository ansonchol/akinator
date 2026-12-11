#ifndef GUESS_ANIMAL_APP_H
#define GUESS_ANIMAL_APP_H

#include "core/struct.h"

// Настройка консоли и главный цикл
void SetupConsole();
void RunApplication(GameTree* tree, const char* tree_path, FILE* dump_file);
void CreateDefaultTree(GameTree* tree);
void PrintMainMenu();

// Обработка выбора пользователя
int  HandleMenuChoice(int choice, GameTree* tree, const char* tree_path, FILE** dump_file);

// Безопасный ввод
int  ReadYesNo(const char* prompt);
int  ReadChoice(const char* prompt, int min, int max);
void ReadLine(char* buffer, int size, const char* prompt);
void FlushInput();

#endif
