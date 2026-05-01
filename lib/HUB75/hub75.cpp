#include "hub755.h"



void formatEnergy(char* buf, size_t len, uint64_t wh) {
    if (wh >= 1000) {
        snprintf(buf, len, "%" PRIu64 ",%" PRIu64 " Wh", wh / 1000, wh % 1000);
    } else {
        snprintf(buf, len, "%" PRIu64 " Wh", wh);
    }
}