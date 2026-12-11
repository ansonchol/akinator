#ifndef GUESS_ANIMAL_GRAPHVIZ_H
#define GUESS_ANIMAL_GRAPHVIZ_H

#include "core/struct.h"

#define HTML_FILE "dump/dump.html"
#define DOT_FILE  "dump/dump.dot"
#define SVG_FILE  "dump/dump.svg"

// Работа с HTML-файлом
FILE* OpenDumpFile();
void  CloseDumpFile(FILE* file);
void  OpenInBrowser(const char* path);

// Генерация графа
void  DumpTree(FILE* html, GameTree* tree, TreeNode* error_node);
void  WriteDotNode(FILE* dot, TreeNode* node, TreeNode* error_node);

#endif
