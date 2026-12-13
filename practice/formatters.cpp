#include <stdio.h>
#include <stdint.h>

void format_price(uint32_t price) {
    printf("$%u.%02u\n", price / 10000, (price % 10000)/100);
}

void format_time(uint64_t time) {
    uint64_t ns_prec = 1000000000;
    uint64_t hours = time / (3600*ns_prec);
    time -= hours * (3600*ns_prec);
    uint64_t minutes = time / (60*ns_prec);
    time -= minutes * (60*ns_prec);
    uint64_t seconds = time / (ns_prec);
    time -= seconds * ns_prec;
    printf("%02llu:%02llu:%02llu.%09llu\n", hours, minutes, seconds, time);
}

int main(void) {
    format_price(0);
    format_time(0);
    
    printf("\n");

    format_price(1895000);
    format_time(34200000000000);

    printf("\n");

    format_price(2000000000);
    format_time(86400000000000);

    return 0;
}
