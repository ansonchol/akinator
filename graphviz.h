#ifndef GUESS_ANIMAL_GRAPHVIZ_H
#define GUESS_ANIMAL_GRAPHVIZ_H

#include <stdio.h>
#include "struct.h"

extern const char* HTML_FILE;
extern const char* DOT_FILE;
extern const char* SVG_FILE;

FILE* OpenDumpFile();
void  CloseDumpFile(FILE* file);
void  DumpTree(FILE* html, GameTree* tree, TreeNode* dump_error_node);

void  WriteDotNode(FILE* dot, TreeNode* node, TreeNode* error_node);
void  OpenInBrowser(const char* path);

#endif
