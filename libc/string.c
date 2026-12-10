#include "string.h"

uint32_t strtoul(char const* str, char** const end, uint8_t const base) {
    uint32_t res = 0;
    for (; *str; str++) {
        res = (res * 10) + (*str - '0');
    }
    (void)base;
    (void)end;
    return res;
}
