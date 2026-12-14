#include <stdio.h>
#include <stdint.h>
#include <string.h>

static int g_failures = 0;

#define TEST_FORMAT_PRICE(actual, expected, label)                                                       \
    do {                                                                                                 \
       const char *a_ = (actual);                                                                        \
       const char *e_ = (expected);                                                                      \
       if (strcmp(a_, e_) == 0) {                                                                        \
            printf("PASS  %-24s \"%s\"\n", (label), a_);                                                 \
       } else {                                                                                          \
            printf("FAIL  %-24s got \"%s\" want \"%s\" (%s):(%d)", (label), a_, e_, __FILE__, __LINE__); \
            g_failures++;                                                                                \
       }                                                                                                 \
    } while(0)
    
#define TEST_FORMAT_TIME(actual, expected, label) \
    do { \
        const char *a_ = (actual); \
        const char *e_ = (expected); \
        if (strcmp(a_, e_) == 0) { \
            printf("PASS  %-24s \"%s\"\n", (label), a_); \
        } else { \
            printf("FAIL  %-24s got \"%s\" want \"%s\" (%s):(%d)", (label), a_, e_, __FILE__, __LINE__); \
            g_failures++; \
        } \
    } while(0)

int format_price(char *buffer, size_t len, uint32_t price) {
    if (buffer == NULL) {
        return 0;
    }
    
    return snprintf(buffer, len, "%u.%04u", price / 10000, price % 10000);
}

int format_time(char *buffer, size_t len, uint64_t time) {
    if (buffer == NULL) {
        return 0;
    }

    uint64_t ns_prec = 1000000000;
    uint64_t hours = time / (3600*ns_prec);
    time -= hours * (3600*ns_prec);
    uint64_t minutes = time / (60*ns_prec);
    time -= minutes * (60*ns_prec);
    uint64_t seconds = time / (ns_prec);
    time -= seconds * ns_prec;
    return snprintf(buffer, len, "%02llu:%02llu:%02llu.%09llu", hours, minutes, seconds, time);
}

int main(void) {
    char price_buffer[20];
    char time_buffer[30];

    format_price(price_buffer, 20, 0);
    format_time(time_buffer, 30, 0);

    TEST_FORMAT_PRICE(price_buffer, "0.0000", "price zero case: ");
    TEST_FORMAT_TIME(time_buffer, "00:00:00.000000000", "time zero case: ");
    printf("\n");
    
    /*printf("%s\n", price_buffer);
    printf("%s\n", time_buffer);
    printf("\n");*/

    format_price(price_buffer, 20, 1895000);
    format_time(time_buffer, 30, 34200000000000);

    TEST_FORMAT_PRICE(price_buffer, "189.5000", "price base case: ");
    TEST_FORMAT_TIME(time_buffer, "09:30:00.000000000", "time market open case:");
    printf("\n");

    /*printf("%s\n", price_buffer);
    printf("%s\n", time_buffer);
    printf("\n");*/

    format_price(price_buffer, 20, 2000000000);
    format_time(time_buffer, 30, 86400000000000);

    TEST_FORMAT_PRICE(price_buffer, "200000.0000", "price max itch case: ");
    TEST_FORMAT_TIME(time_buffer, "24:00:00.000000000", "time max hours case:");
    printf("\n");

    /*printf("%s\n", price_buffer);
    printf("%s\n", time_buffer);
    printf("\n");*/

    format_price(price_buffer, 20, UINT32_MAX);
    format_time(time_buffer, 30, UINT64_MAX);

    TEST_FORMAT_PRICE(price_buffer, "429496.7295", "price UINT32_MAX case: ");
    TEST_FORMAT_TIME(time_buffer, "5124095:34:33.709551615", "time UINT64_MAX hours case:");
    printf("\n");
    
    /*printf("%s\n", price_buffer);
    printf("%s\n", time_buffer);
    printf("\n");*/


    return 0;
}
