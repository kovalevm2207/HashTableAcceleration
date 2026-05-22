#include "List.h"

ListErr_t ListCtor(List_t* list)
{
    int status_value = LIST_OK;
    int* status = &status_value;

    CHECK_PTR(list, LIST)
    CHECK_STATUS_AND_IF_NOK_RETURN(NULL_LIST)

    LIST_SIZE = INITIAL_SIZE;
    LIST_MAX_INDEX = LIST_SIZE - 1;

    DATA_PTR = (ListData_t*) calloc(LIST_SIZE, sizeof(ListData_t));
    CHECK_PTR(DATA_PTR, DATA)

    NEXT_PTR = (long*) calloc(LIST_SIZE, sizeof(long));
    CHECK_PTR(NEXT_PTR, NEXT)

    PREV_PTR = (long*) calloc(LIST_SIZE, sizeof(long));
    CHECK_PTR(PREV_PTR, PREV)

    CHECK_STATUS_AND_IF_NOK_RETURN((ListErr_t) *status)

    LIST_FREE = 1;
    DATA_HASH(0) = POISON;
    NEXT(0)   = 0;
    PREV(0)   = 0;

    for (int i = 1; i < LIST_SIZE; i++)
    {
        DATA_HASH(i) = POISON;
        PREV(i) = i - 1;
        NEXT(i) = i + 1;
    }

    NEXT(LIST_MAX_INDEX) = 0;

    ON_DEBUG(ListVerify(list, status))
    CHECK_STATUS_AND_IF_NOK_RETURN((ListErr_t) *status)

    return (ListErr_t) *status;
}

ListErr_t ListResize(List_t* list, long new_size)
{
    int status_value = LIST_OK;
    int* status = &status_value;

    CHECK_PTR(list, LIST)
    CHECK_STATUS_AND_IF_NOK_RETURN(NULL_LIST)

    if (new_size <= LIST_SIZE)
    {
        return LIST_OK;
    }

    long old_size = LIST_SIZE;
    long old_max_index = LIST_MAX_INDEX;

    // Сохраняем старый указатель на FREE для правильного связывания
    long old_free = LIST_FREE;

    ListData_t* new_data = (ListData_t*) realloc(DATA_PTR, new_size * sizeof(ListData_t));
    if (new_data == NULL)
    {
        *status |= RESIZE_ERROR;
        return (ListErr_t) *status;
    }
    DATA_PTR = new_data;

    long* new_next = (long*) realloc(NEXT_PTR, new_size * sizeof(long));
    if (new_next == NULL)
    {
        *status |= RESIZE_ERROR;
        return (ListErr_t) *status;
    }
    NEXT_PTR = new_next;

    long* new_prev = (long*) realloc(PREV_PTR, new_size * sizeof(long));
    if (new_prev == NULL)
    {
        *status |= RESIZE_ERROR;
        return (ListErr_t) *status;
    }
    PREV_PTR = new_prev;

    // Инициализируем новые элементы
    for (long i = old_size; i < new_size; i++)
    {
        DATA_HASH(i) = POISON;
        PREV(i) = i - 1;
        NEXT(i) = i + 1;
    }
    NEXT(new_size - 1) = 0;

    // Обновляем список свободных элементов
    if (old_free == 0)
    {
        // Если свободных не было, все новые элементы становятся свободными
        LIST_FREE = old_size;
    }
    else
    {
        // Находим последний элемент в списке свободных
        long last_free = old_free;
        while (NEXT(last_free) != 0 && NEXT(last_free) < old_size)
        {
            last_free = NEXT(last_free);
        }
        // Связываем старый список свободных с новыми элементами
        NEXT(last_free) = old_size;
        PREV(old_size) = last_free;
        // LIST_FREE остается без изменений
    }

    LIST_SIZE = new_size;
    LIST_MAX_INDEX = new_size - 1;

    ON_DEBUG(printf("Resized list from %ld to %ld\n", old_size, new_size));

    return (ListErr_t) *status;
}

long InsertAfter_(long pos, ListData_t value, List_t* list)
{
    int status_value = LIST_OK;
    int* status = &status_value;

    CHECK_PTR(list, LIST)
    CHECK_STATUS_AND_IF_NOK_RETURN(-1)

    ON_DEBUG(ListVerify(list, status))
    CHECK_STATUS_AND_IF_NOK_RETURN(-1)

    // Check if we need to resize
    if (LIST_FREE == 0)
    {
        long new_size = LIST_SIZE * GROWTH_FACTOR;
        ListErr_t resize_status = ListResize(list, new_size);
        if (resize_status != LIST_OK)
        {
            *status |= resize_status;
            return -1;
        }
    }

    long new_elem = LIST_FREE;
    DATA(new_elem) = value;
    LIST_FREE = NEXT(new_elem);

    NEXT(new_elem) = NEXT(pos);
    PREV(new_elem) = pos;

    PREV(NEXT(pos)) = new_elem;
    NEXT(pos) = new_elem;

    ON_DEBUG(ListVerify(list, status))
    CHECK_STATUS_AND_IF_NOK_RETURN(-1)

    return new_elem;
}

long InsertBefore_(long pos, ListData_t value, List_t* list)
{
    int status_value = LIST_OK;
    int* status = &status_value;

    CHECK_PTR(list, LIST)
    CHECK_STATUS_AND_IF_NOK_RETURN(-1)

    ON_DEBUG(ListVerify(list, status))
    CHECK_STATUS_AND_IF_NOK_RETURN(-1)

    // Check if we need to resize
    if (LIST_FREE == 0)
    {
        long new_size = LIST_SIZE * GROWTH_FACTOR;
        ListErr_t resize_status = ListResize(list, new_size);
        if (resize_status != LIST_OK)
        {
            *status |= resize_status;
            return -1;
        }
    }

    long new_elem = LIST_FREE;
    DATA(new_elem) = value;
    LIST_FREE = NEXT(new_elem);

    PREV(new_elem) = PREV(pos);
    NEXT(new_elem) = pos;

    NEXT(PREV(pos)) = new_elem;
    PREV(pos) = new_elem;

    ON_DEBUG(ListVerify(list, status))
    CHECK_STATUS_AND_IF_NOK_RETURN(-1)

    return new_elem;
}

long DeleteAfter_(long pos, List_t* list)
{
    int status_value = LIST_OK;
    int* status = &status_value;

    CHECK_PTR(list, LIST)
    CHECK_STATUS_AND_IF_NOK_RETURN(-1)

    ON_DEBUG(ListVerify(list, status))
    CHECK_STATUS_AND_IF_NOK_RETURN(-1)

    long del_elem = NEXT(pos);

    if (del_elem == 0)
    {
        *status |= INVALID_INDEX_IN_FUNC_ARG;
        return -1;
    }

    NEXT(pos) = NEXT(del_elem);
    PREV(NEXT(del_elem)) = pos;

    NEXT(del_elem) = LIST_FREE;
    PREV(del_elem) = PREV(LIST_FREE);

    if (LIST_FREE != 0)
    {
        PREV(LIST_FREE) = del_elem;
    }

    LIST_FREE = del_elem;
    DATA_HASH(del_elem) = POISON;

    ON_DEBUG(ListVerify(list, status))
    CHECK_STATUS_AND_IF_NOK_RETURN(-1)

    return del_elem;
}

long DeleteBefore_(long pos, List_t* list)
{
    int status_value = LIST_OK;
    int* status = &status_value;

    CHECK_PTR(list, LIST)
    CHECK_STATUS_AND_IF_NOK_RETURN(-1)

    ON_DEBUG(ListVerify(list, status))
    CHECK_STATUS_AND_IF_NOK_RETURN(-1)

    long del_elem = PREV(pos);

    if (del_elem == 0)
    {
        *status |= INVALID_INDEX_IN_FUNC_ARG;
        return -1;
    }

    NEXT(PREV(del_elem)) = pos;
    PREV(pos) = PREV(del_elem);

    NEXT(del_elem) = LIST_FREE;
    PREV(del_elem) = PREV(LIST_FREE);

    if (LIST_FREE != 0)
    {
        PREV(LIST_FREE) = del_elem;
    }

    LIST_FREE = del_elem;
    DATA_HASH(del_elem) = POISON;

    ON_DEBUG(ListVerify(list, status))
    CHECK_STATUS_AND_IF_NOK_RETURN(-1)

    return del_elem;
}

ListErr_t ListDtor_(List_t* list)
{
    int status_value = LIST_OK;
    int* status = &status_value;

    CHECK_PTR(list, LIST)
    CHECK_STATUS_AND_IF_NOK_RETURN(NULL_LIST)

    free(PREV_PTR);
    free(NEXT_PTR);
    free(DATA_PTR);

    PREV_PTR = NULL;
    NEXT_PTR = NULL;
    DATA_PTR = NULL;
    LIST_FREE = 0;
    LIST_SIZE = 0;
    LIST_MAX_INDEX = 0;

    return LIST_OK;
}

ListErr_t ListVerify(List_t* list, int* status)
{
    ON_DEBUG(printf("Searching for null pointers on next, prev and data...\n"))
    CHECK_PTR(NEXT_PTR, NEXT)
    CHECK_PTR(PREV_PTR, PREV)
    CHECK_PTR(DATA_PTR, DATA)
    if (*status != LIST_OK && *status != LIST_OK + POISON_DATA) return (ListErr_t) *status;

    ON_DEBUG(printf("Checking for random POISON data match in occupied elements...\n"))
    if (LIST_FREE == 0 && DATA_HASH(LIST_FREE) != POISON) *status |= POISON_DATA;

    *status |= check_prev_and_next(list);
    ON_DEBUG(printf("Checking for valid free value...\n"))
    if (LIST_FREE > LIST_MAX_INDEX || LIST_FREE < 0) *status |= INVALID_FREE_INDEX;

    if (DATA_HASH(LIST_FREE) != POISON && LIST_FREE != 0) *status |= FREE_ELEM_NOT_POISON;

    return LIST_OK;
}

ListErr_t check_prev_and_next(List_t* list)
{
    #define INVALID_INDEX(index) errors[error].get_elem(list, index) > LIST_MAX_INDEX || errors[error].get_elem(list, index) < 0

    int status = LIST_OK;

    struct
    {
        ListErr_t invalid_index;
        ListErr_t cycle_err;
        long (* get_elem)(List_t* list, long index);
        const char* verify_name;
    } errors[] = {
        {INVALID_NEXT_INDEX, NEXT_CYCLE_ERR, get_next, "NEXT"},
        {INVALID_PREV_INDEX, PREV_CYCLE_ERR, get_prev, "PREV"}
    };

    for (size_t error = 0; error < sizeof(errors)/sizeof(errors[0]); error++)
    {
        ON_DEBUG(printf("Checking array %s:\n", errors[error].verify_name))

        for (int cur_index = 0; cur_index < LIST_SIZE; cur_index++)
        {
            if (INVALID_INDEX(cur_index))
            {
                ON_DEBUG(printf(RED_COLOR "Element with index %d has invalid %s value\n" RESET, cur_index, errors[error].verify_name));
                status |= errors[error].invalid_index;
            }
            else if (DATA_HASH(cur_index) != POISON)
            {
                ON_DEBUG(printf(GREEN_COLOR " %s value of index %d is valid\n" RESET, errors[error].verify_name, cur_index));
                long index = cur_index;
                for (int i = 0; i < LIST_SIZE; i++)
                {
                    if (INVALID_INDEX(index))
                    {
                        ON_DEBUG(printf(RED_COLOR "Element with index %ld has invalid %s value\n" RESET, index, errors[error].verify_name));
                        status |= errors[error].invalid_index;
                        break;
                    }
                    if (index == 0)
                    {
                        ON_DEBUG(printf(GREEN_COLOR "No false cycle detected\n" RESET));
                        break;
                    }
                    index = errors[error].get_elem(list, index);
                }

                if(index != 0 && !(INVALID_INDEX(index)))
                {
                    status |= errors[error].cycle_err;
                    ON_DEBUG(printf(RED_COLOR "False cycle detected\n" RESET));
                }

            }
        }
    }

    return (ListErr_t) status;
}

long get_next(List_t* list, long index) {return NEXT(index);}

long get_prev(List_t* list, long index) {return PREV(index);}

long get_free(List_t* list, long index) {(void) index; return LIST_FREE;}
