#ifndef GUESS_ANIMAL_APP_H
#define GUESS_ANIMAL_APP_H

#include <stdio.h>
#include "struct.h"

void SetupConsole();
void CreateDefaultTree(GameTree* tree);
void RunApplication(GameTree* tree, const char* tree_path, FILE* dump_file);
void PrintMainMenu();

int  HandleMenuChoice(int choice, GameTree* tree,
                      const char* tree_path, FILE** dump_file);

int  ReadYesNo(const char* prompt);
int  ReadChoice(const char* prompt, int min, int max);
void ReadLine(char* buffer, int size, const char* prompt);
void FlushInput();

#endif
