#include "../decomp.h"

/* the C runtime's __init_numeric: the current locale's decimal point, thousands separator and grouping */
#define POINT GAME_VAR(uint32_t, 0xa539fc)
#define THOUSANDS GAME_VAR(uint32_t, 0xa53a00)
#define GROUPING GAME_VAR(uint32_t, 0xa53a04)
#define LCONV GAME_VAR(uint32_t *, ADDR(Locale_Conventions))

/* lets go of the three numeric strings and empties their slots */
static void Locale_FreeNumericStrings(void) {
    CALL(Crt_Free, POINT);
    CALL(Crt_Free, THOUSANDS);
    CALL(Crt_Free, GROUPING);
    POINT = THOUSANDS = GROUPING = 0;
}

GAME_FN(0x5c8a94, CDECLCALL, int, Locale_InitNumeric, (void)) {
    uint32_t country = GAME_VAR(uint16_t, 0xa53a2e);

    if (GAME_VAR(uint32_t, 0xa539e4) != 0) {
        uint32_t failed = CALL(Locale_ReadSetting, 1, country, 0xe, &POINT);
        failed |= CALL(Locale_ReadSetting, 1, country, 0xf, &THOUSANDS);
        failed |= CALL(Locale_ReadSetting, 1, country, 0x10, &GROUPING);
        CALL(Locale_FixGrouping, GROUPING);
        if (failed) {
            Locale_FreeNumericStrings();
            return -1;
        }
        if (LCONV[0] != 0x5f20c8)
            for (int i = 0; i < 3; i++)
                CALL(Crt_Free, LCONV[i]);
        LCONV[0] = POINT;
        LCONV[1] = THOUSANDS;
        LCONV[2] = GROUPING;
    } else {
        Locale_FreeNumericStrings();
        LCONV[0] = CALL(Crt_Malloc, 2);
        if (!LCONV[0]) return -1;
        CALL(Crt_StrCopy, LCONV[0], 0x5ebb00);
        LCONV[1] = CALL(Crt_Malloc, 2);
        if (!LCONV[1]) return -1;
        *(char *)LCONV[1] = '\0';
        LCONV[2] = CALL(Crt_Malloc, 2);
        if (!LCONV[2]) return -1;
        *(char *)LCONV[2] = '\0';
    }

    char decimal = *(char *)LCONV[0];
    GAME_VAR(uint32_t, 0x5f11fc) = 1;
    GAME_VAR(char, ADDR(Locale_DecimalPoint)) = decimal;
    return 0;
}
