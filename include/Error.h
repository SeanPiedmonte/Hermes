#ifndef ERROR_H
#define ERROR_H

#include <stdint.h>

#define ERROR_NEG_HEADER_LEN 1
#define ERROR_MESSAGE_OVERFLOW 2
#define ERROR_INVALID_MSG_LENGTH 3

enum ResType {
    Res,
    ProcessPktResult,
};

typedef struct Result {
    ResType type;
    int32_t error;
    union {
        uint8_t  none;
        uint64_t msg_count;
    };
} Result;

#endif
