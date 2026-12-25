#include "../decomp.h"

/* Builds the composite string from the category table behind the buffer pointer. If every entry's
 * second string matches the previous one, the buffer is freed and that string is returned. */
GAME_FN(0x5c49c9, CDECLCALL, uint32_t, Locale_BuildCompositeString, (void)) {
    const uint32_t *entries = &Locale_Categories[2];   /* three pointers per entry, the first two are strings */
    uint32_t all_same = 1;

    if (Locale_Categories[0] == 0) {
        Locale_Categories[0] = CALL(Crt_Malloc, 0x351);
    }
    *(uint8_t *)(uintptr_t)Locale_Categories[0] = 0;
    CALL(Locale_ConcatStrings, Locale_Categories[0], 3, entries[0], ADDR(Locale_EqualsStr), entries[1]);

    const uint32_t *entry = entries;
    for (uint32_t count = 0; count < 4; count++) {
        const uint32_t *next = entry + 3;
        CALL(Crt_StrAppend, Locale_Categories[0], ADDR(Locale_SemicolonStr));
        if (CALL(Crt_StrCmp, entry[1], next[1]) != 0) {
            all_same = 0;
        }
        CALL(Locale_ConcatStrings, Locale_Categories[0], 3, next[0], ADDR(Locale_EqualsStr), next[1]);
        entry = next;
    }

    if (!all_same) {
        return Locale_Categories[0];
    }
    CALL(Crt_Free, Locale_Categories[0]);
    Locale_Categories[0] = 0;
    return entries[4];
}
