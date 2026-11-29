/*
* Single pkt add tests
*/

#include "StockType.h"
#include "Parser.h"
#include "Reader.h"
#include "stdio.h"

#define PKT_SIZE 1500

int main(int argc, char** argv) {
    i32 res = 0;
    u8 buffer[PKT_SIZE];
    if (argc < 2) {
        printf("USAGE: ./single_add_test <filename>\n");
        return 1;
    }

    FILE *src_file = fopen(argv[1], "r");
    if (src_file == NULL) {
        printf("Unable to open file\n");
        return 2;
    }
    
    res = read_to_memory_from_file(src_file, buffer, PKT_SIZE);
    if (res) {
        printf("Error reading from file\n");
        return res;
    }
    
    Message messages[103];
    res = process_pkt(buffer, PKT_SIZE, messages, 103);
    if (res) {
        return res;
    }

    return 0;
}
