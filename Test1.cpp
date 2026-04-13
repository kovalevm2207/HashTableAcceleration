#include <stdio.h>
#include <stat.h>

#include "HashTable.h"

const int HASH_TABLE_SIZE = 4001;

size_t FileSize(const char* file_name);

int main(const int argc, const char* const argv[])
{
    assert(argc && "Zero argc ?!"); assert(argv && "Null argv wtf ?!");

    FILE* file = fopen(argv[1], "r");
    assert(file && "Can't open your file");

    HashTable_t table = CreateHashTable(file, FileSize(file), HASH_TABLE_SIZE);

    fclose(file); file = NULL;

    HTData_t result = FindElem(table, "Then");

    // display all information about word we had found

    DtorHashTable(&table);

    return 0;
}

size_t FileSize(const char* file_name)
{
    assert(file_name && "Null file ptr");

    struct stat file_info = {0};
    stat(file_name, &file_info);

    return file_info.st_size;
}
