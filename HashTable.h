#ifndef     KOVALEV_HASH_TABLE
#define     KOVALEV_HASH_TABLE

#include    <assert.h>
#include    <stdio.h>
#include    "List.h"    // may be somthing else ...

typedef ListData_t Elem_t;
typedef List_t HTData_t;
typedef ElemData_t const char*;

typedef struct
{
    HTData_t* table;                                    // array of list's structures
    ULL (* HashFunc)(const char* const elem) HashFunc;  // ptr on function for hashing
    ULL size;                                           // sizeof(table)
} HashTable_t;


HashTable_t* CreateHashTable(FILE* Source, size_t ElemNum, size_t HTSize, ULL (* HashFunc)(const char* const elem));

bool DtorHashTable(HashTable_t** ptr);

Elem_t FindElem(HashTable_t* HashTable, ElemData_t elem);


#endif
