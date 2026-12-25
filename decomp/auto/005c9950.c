#include "../decomp.h"

/* scans a 10-entry table of language codes; returns 0 if the value is present, 1 otherwise */
GAME_FN(0x5c9950, CDECLCALL, uint32_t, Locale_IsNotInLangTable, (uint16_t value)) {
    for (const uint16_t *entry = (const uint16_t *)ADDR(Locale_LangIds); (uint32_t)entry < ADDR(Locale_CountryTable); entry++) {
        if (value == *entry) {
            return 0;
        }
    }
    return 1;
}
