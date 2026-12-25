#include "../decomp.h"

/* copies the name, then appends the extension and suffix fields when they are not empty */
GAME_FN(0x5c4c8b, CDECLCALL, uint32_t, Locale_CombineNameRecord, (uint8_t *dst, uint8_t *record)) {
    uint32_t result;
    CALL(Crt_StrCopy, dst, record);
    if (record[0x40] != 0)
        CALL(Locale_ConcatStrings, dst, 2, ADDR(Locale_UnderscoreStr), record + 0x40);
    result = (uint32_t)(record + 0x80);
    if (record[0x80] != 0)
        result = CALL(Locale_ConcatStrings, dst, 2, ADDR(Shared_CurrentDirName), record + 0x80);
    return result;
}
