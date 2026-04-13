#ifndef LIST
#define LIST

#include "ListBase.h"

ListErr_t ListCtor(List_t* indexes);
long InsertAfter_(long pos, ListData_t value, List_t* list);
long InsertBefore_(long pos, ListData_t value, List_t* list);
long DeleteAfter_(long pos, List_t* list);
long DeleteBefore_(long pos, List_t* list);
ListErr_t ListDump_ (List_t* indexes, int* status, const char* func, const char* file, int line);
ListErr_t ListDtor_ (List_t* indexes);
ListErr_t ListVerify(List_t* list, int* status);
ListErr_t check_prev_and_next(List_t* list);

long get_next(List_t* list, long index);
long get_prev(List_t* list, long index);
long get_free(List_t* list, long index);

#define InsertAfter(pos, value, list) InsertAfter_(pos, value, list)
#define InsertBefore(pos, value, list) InsertBefore_(pos, value, list)
#define DeleteAfter(pos, list) DeleteAfter_(pos, list)
#define DeleteBefore(pos, list) DeleteBefore_(pos, list)
#define ListDtor(list) ListDtor_(list)
#define ListDump(list, status) ListDump_(list, status, __func__, __FILE__, __LINE__)

#endif // LIST

