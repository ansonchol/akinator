#ifndef GUESS_ANIMAL_GRAPHVIZ_H
#define GUESS_ANIMAL_GRAPHVIZ_H

#include "struct.h"

#define HTML_FILE "dump.html"
#define DOT_FILE  "dump.dot"
#define SVG_FILE  "dump.svg"

FILE* OpenDumpFile();
void  CloseDumpFile(FILE* file);
void  DumpTree(FILE* html, GameTree* tree, TreeNode* dump_error_node);

void  WriteDotNode(FILE* dot, TreeNode* node, TreeNode* error_node);
void  OpenInBrowser(const char* path);

#endif
