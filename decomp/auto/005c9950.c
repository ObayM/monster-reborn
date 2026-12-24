#include "../decomp.h"

/* scans a 10-entry word table at 0x5f1814; returns 0 if the value is present, 1 otherwise */
GAME_FN(0x5c9950, CDECLCALL, uint32_t, Table_ContainsWord_5c9950, (uint16_t value)) {
    const uint16_t *p = (const uint16_t *)0x5f1814;
    do {
        if (value == *p) {
            return 0;
        }
        p++;
    } while ((uint32_t)p < 0x5f1828);
    return 1;
}
