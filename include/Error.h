#ifndef ERROR_H
#define ERROR_H

#define ERROR_ZERO_HEADER_LEN 1
#define ERROR_TRUNCATED_MESSAGE 2 

typedef struct Result {
    unsigned long buf_pos;
    int error;
} Result;

#endif
