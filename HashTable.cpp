#include "HashTable.h"

const size_t MAX_WORD_LEN = 64;
char* ReadFileToBuffer(const char* const Source);

HashTable_t CreateHashTable(const char* const Source, size_t HTSize, ULL (* HashFunc)(const char* const elem))
{
    assert(Source && "Null file ptr");
    assert(HTSize && "Can't create zero size table");
    assert(HashFunc && "Null HashFunc ptr");

    HashTable_t table
    {
        .size = HTSize,
        .HashFunc = *HashFunc,
        .source = ReadFileToBuffer(Source),
        .table = GetFilledTable(table.source, HTSize, table.HashFunc)
    };

    return table;
}

HTData* GetFilledTable()

bool DtorHashTable(HashTable_t** ptr)
{
}

Elem_t FindElem(HashTable_t* HashTable, ElemData_t elem)
{
}

char* ReadFileToBuffer(const char* const Source)
{
    assert(Source != NULL);

    FILE* file = fopen(Source, "rb");
    assert(file && "Can't open the file");

    size_t size = FileSize(file);

    char* Buffer = (char*) calloc(size + 1, sizeof(char));
    assert(Buffer && "Memory allocation err");

    size = fread(file, Buffer, size + 1);

    assert(size && "Can't read bytes from the Source");
    Buffer[size] = '\0';

    fclose(file); file = NULL;

    return Buffer;
}

size_t FileSize(FILE* file)
{
    fseek(file, 0, SEEK_END);  // Move ptr to the end of the file
    size_t size = ftell(file); // get position (size in bytes)
    fseek(file, 0, SEEK_SET);  // return ptr to start

    return size;
}
