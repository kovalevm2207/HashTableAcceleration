#include <stdio.h>

#include "HashTable.h"

const ULL HASH_TABLE_SIZE = 4001;

ULL HashFunc0(const char* elem);

int main(const int argc, const char* const argv[])
{
    assert(argc >= 2 && "Usage: program <filename>"); assert(argv && "Null argv wtf ?!");

    HashTable_t table = CreateHashTable(argv[1], HASH_TABLE_SIZE, HashFunc0);

    HTData_t result = FindElem(table, "Then");

    // display all information about element we had found

    DtorHashTable(&table);

    return 0;
}

ULL HashFunc0(const char* const elem)
{
    (void) elem;
    return 0;
}
