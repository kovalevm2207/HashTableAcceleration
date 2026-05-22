#ifndef LIST_BASE
#define LIST_BASE

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "color_print.h"

typedef unsigned long long ULL;

typedef struct
{
    ULL hash;
    ULL pos;
    const char** ElemPtr;
} ListData_t;

typedef struct
{
    long        free;       // number of next free list's element
    long        size;       // current size of arrays
    long        max_index;  // maximum index (size - 1)
    ListData_t* DataPtr;    // lineray array with values
    long*       next;       // array with next elements
    long*       prev;       // array with previous elements
} List_t;

typedef enum
{
    LIST_OK                   = 1 << 0,
    NULL_PTR                  = 1 << 1,
    NULL_LIST                 = 1 << 2,
    NULL_DATA                 = 1 << 3,
    NULL_NEXT                 = 1 << 4,
    NULL_PREV                 = 1 << 5,
    POISON_DATA               = 1 << 6,
    INVALID_NEXT_INDEX        = 1 << 7,
    INVALID_PREV_INDEX        = 1 << 8,
    NEXT_CYCLE_ERR            = 1 << 9,
    PREV_CYCLE_ERR            = 1 << 10,
    INVALID_FREE_INDEX        = 1 << 11,
    INVALID_INDEX_IN_FUNC_ARG = 1 << 12,
    FREE_ELEM_NOT_POISON      = 1 << 13,
    RESIZE_ERROR              = 1 << 14,
    LIST_FULL                 = 1 << 15
} ListErr_t;

const int INITIAL_SIZE   = 16;       // начальный размер списка
const ULL POISON         = 0xC0CE;
const int GROWTH_FACTOR  = 2;        // множитель роста (было 100, исправляем на 2)
const int MAX_FILE_NAME  = 100;

#define DATA(index)      list->DataPtr[index]
#define DATA_HASH(index) list->DataPtr[index].hash
#define NEXT(index)      list->next[index]
#define PREV(index)      list->prev[index]
#define DATA_PTR         list->DataPtr
#define NEXT_PTR         list->next
#define PREV_PTR         list->prev
#define LIST_FREE        list->free
#define LIST_SIZE        list->size
#define LIST_MAX_INDEX   list->max_index

#ifdef DEBUG
    #define ON_DEBUG(func) func;
    #define CHECK_STATUS_AND_IF_NOK_RETURN(return_value) if (*status != LIST_OK && *status != LIST_OK + POISON_DATA) \
                                       {                                                                             \
                                            return return_value;                                                     \
                                       }

    #define CHECK_PTR(param, name) if (param == NULL)            \
                                    {                            \
                                        *status |= NULL_##name;  \
                                    }

#else
    #define ON_DEBUG(func)
    #define CHECK_PTR(param, name) (void) status;
    #define CHECK_STATUS_AND_IF_NOK_RETURN(return_value)
#endif

#endif // LIST_BASE
