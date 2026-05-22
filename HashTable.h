#ifndef     KOVALEV_HASH_TABLE
#define     KOVALEV_HASH_TABLE

#include    <assert.h>
#include    <stdio.h>
#include    "List.h"    // may be somthing else ...

typedef ListData_t Elem_t;
typedef List_t HTData_t;
typedef const char* ElemData_t;

typedef struct
{
    ULL size;                                  // sizeof(table)
    ULL (* HashFunc)(const char* const elem);  // ptr on function for hashing
    ElemData_t source;                         // source for building hash table
    HTData_t* table;                           // array of list's structures
} HashTable_t;


HashTable_t CreateHashTable(const char* const Source, size_t HTSize, ULL (* HashFunc)(const char* const elem));
bool DtorHashTable(HashTable_t** ptr);
Elem_t FindElem(HashTable_t* HashTable, ElemData_t elem);
size_t FileSize(FILE* file);


#endif
