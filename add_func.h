#ifndef ADD_FUNC
#define ADD_FUNC
#include <stdint.h>  // для uint32_t
#include <stddef.h>  // для size_t

typedef uint32_t ErrorType;
#define SIZE_LIST 15

enum Err_t {

    SUCCESS = 0,
    MEMORY_ALLOCATION_ERROR  = 1 << 0,
    NULL_POINTER_TO_LIST     = 1 << 1,
    NULL_POINTER_TO_LIST_PAR = 1 << 2,
    INDEX_OUT_OF_RANGE       = 1 << 3,
    ERROR_FREE_DATA          = 1 << 4,
    ERROR_NEXT_INDEX         = 1 << 5,
    ERROR_PREV_INDEX         = 1 << 6,
    NULL_POINTER             = 1 << 7,

};

enum ProgramReturn {

    CORRECT,
    INCORRECT,

};

#endif
