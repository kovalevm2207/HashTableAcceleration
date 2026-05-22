#include "ListBase.h"

#ifndef LIST_DUMP
#define LIST_DUMP

#include <time.h>

FILE* StartHTMLfile(void);
ListErr_t CreateDotFile(List_t* list);
void MakeNodes(List_t* list, FILE* file);
void SetOrder(List_t* list, FILE* file);
void MakeArrows(List_t* list, FILE* file);
void PrintStatus(int* status, FILE* file);
void PrintList(List_t* list);
ListErr_t WriteInHtmlFile(List_t* list, ListErr_t* status, const char* func, const char* file, int line);
int EndHTMLfile(List_t* list);

#endif // LIST_DUMP
