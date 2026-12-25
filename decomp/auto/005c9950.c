#include "../decomp.h"

/* scans a 10-entry word table at Locale_LangIds; returns 0 if the value is present, 1 otherwise */
GAME_FN(0x5c9950, CDECLCALL, uint32_t, Locale_IsNotInLangTable, (uint16_t value)) {
    const uint16_t *p = (const uint16_t *)ADDR(Locale_LangIds);
    do {
        if (value == *p) {
            return 0;
        }
        p++;
    } while ((uint32_t)p < ADDR(Locale_CountryTable));
    return 1;
}
