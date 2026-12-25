#include "../decomp.h"

/* Parses a string for slot idx, installs it in the per-slot table, and calls the slot's callback; rolls back if it fails */
GAME_FN(0x5c48ae, CDECLCALL, uint32_t, Locale_InstallCategory, (int32_t idx, uint32_t text)) {
    char name[132];
    uint8_t oldWide[8];
    uint16_t wide[4];
    uint32_t codePage;
    uint32_t *entry = Locale_Categories + idx * 3;
    uint32_t *wideWord = &GAME_VAR(uint32_t, ADDR(Locale_CategoryFlags) + idx * 4);
    uint8_t *wideSlot = &GAME_VAR(uint8_t, ADDR(Locale_CategoryInfo) + idx * 6);

    if (CALL(Locale_ResolveName, text, name, wide, &codePage, idx) == 0)
        return 0;
    uint32_t copy = CALL(Crt_Malloc, CALL(Crt_StrLen, name) + 1);
    if (copy == 0)
        return 0;
    uint32_t oldName = *entry;
    uint32_t savedWord = *wideWord;
    CALL(Memory_MoveBlock, oldWide, wideSlot, 6);
    uint32_t savedCodePage = Locale_CodePage;
    *entry = CALL(Crt_StrCopy, copy, name);
    *wideWord = wide[0];
    CALL(Memory_MoveBlock, wideSlot, wide, 6);
    if (idx == 2)
        Locale_CodePage = codePage;
    if (idx == 1)
        Locale_CollateId = codePage;

    if (CALL_CDECL(entry[1]) != 0) {
        *entry = oldName;
        CALL(Crt_Free, copy);
        *wideWord = savedWord;
        Locale_CodePage = savedCodePage;
        return 0;
    }
    if (oldName != 0x5f0c64)
        CALL(Crt_Free, oldName);
    return *entry;
}
