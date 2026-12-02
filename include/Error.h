#ifndef ERROR_H
#define ERROR_H

#define ERROR_NEG_HEADER_LEN 1

enum ResType {
    Res,
    ProcessPktResult,
};

typedef struct Result {
    ResType type;
    int error;
    union {
        unsigned char none;
        int msg_count;
    };
} Result;

#endif
