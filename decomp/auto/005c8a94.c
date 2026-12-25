#include "../decomp.h"

/* the C runtime's __init_numeric: the current locale's decimal point, thousands separator and grouping */
GAME_FN(0x5c8a94, CDECLCALL, int, InitNumeric_5c8a94, (void)) {
#define POINT GAME_VAR(uint32_t, 0xa539fc)
#define THOUSANDS GAME_VAR(uint32_t, 0xa53a00)
#define GROUPING GAME_VAR(uint32_t, 0xa53a04)
#define LCONV GAME_VAR(uint32_t *, 0x5f2100)
    uint32_t country = GAME_VAR(uint16_t, 0xa53a2e);
    if (GAME_VAR(uint32_t, 0xa539e4) != 0) {
        uint32_t failed = CALL(sub_5cd816, 1, country, 0xe, 0xa539fc);
        failed |= CALL(sub_5cd816, 1, country, 0xf, 0xa53a00);
        failed |= CALL(sub_5cd816, 1, country, 0x10, 0xa53a04);
        CALL(Str_DigitsToValuesStripSemicolon, GROUPING);
        if (failed) {
            CALL(CrtFree_5c50aa, POINT);
            CALL(CrtFree_5c50aa, THOUSANDS);
            CALL(CrtFree_5c50aa, GROUPING);
            POINT = THOUSANDS = GROUPING = 0;
            return -1;
        }
        if (LCONV[0] != 0x5f20c8) for (int i = 0; i < 3; i++) CALL(CrtFree_5c50aa, LCONV[i]);
        LCONV[0] = POINT;
        LCONV[1] = THOUSANDS;
        LCONV[2] = GROUPING;
    } else {
        CALL(CrtFree_5c50aa, POINT);
        CALL(CrtFree_5c50aa, THOUSANDS);
        CALL(CrtFree_5c50aa, GROUPING);
        POINT = THOUSANDS = GROUPING = 0;
        uint32_t text = CALL(malloc_5c5b32, 2);
        LCONV[0] = text;
        if (LCONV[0] == 0) return -1;
        CALL(strcpy_5c91b0, LCONV[0], 0x5ebb00);
        text = CALL(malloc_5c5b32, 2);
        LCONV[1] = text;
        if (LCONV[1] == 0) return -1;
        *(char *)LCONV[1] = 0;
        text = CALL(malloc_5c5b32, 2);
        LCONV[2] = text;
        if (LCONV[2] == 0) return -1;
        *(char *)LCONV[2] = 0;
    }
    char point = *(char *)LCONV[0];
    GAME_VAR(uint32_t, 0x5f11fc) = 1;
    GAME_VAR(char, 0x5f11f8) = point;
    return 0;
}
