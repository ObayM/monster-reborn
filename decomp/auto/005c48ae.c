#include "../decomp.h"

/* Parses a string for slot idx, installs it in the per-slot table, and calls the slot's callback; rolls back if it fails */
GAME_FN(0x5c48ae, CDECLCALL, uint32_t, Locale_InstallCategory, (int32_t idx, uint32_t arg)) {
    char buf[132];
    uint8_t tmp[8];
    uint32_t val;
    uint32_t saved;
    uint16_t pk[4];
    uint32_t local_c;
    uint32_t saved_ec;
    uint32_t old;
    uint32_t pv;
    uint32_t slot = (uint32_t)idx * 12;
    uint32_t ebx = ADDR(Locale_CategoryFlags) + (uint32_t)idx * 4;

    if (CALL(Locale_ResolveName, arg, buf, pk, &val, idx) == 0)
        return 0;
    pv = CALL(Crt_Malloc, CALL(Crt_StrLen, buf) + 1);
    if (pv == 0)
        return 0;
    old = GAME_VAR(uint32_t, ADDR(Locale_Categories) + slot);
    saved = GAME_VAR(uint32_t, ebx);
    local_c = ADDR(Locale_CategoryInfo) + (uint32_t)idx * 6 * 1;
    CALL(Memory_MoveBlock, tmp, local_c, 6);
    saved_ec = Locale_CodePage;
    GAME_VAR(uint32_t, ADDR(Locale_Categories) + slot) = CALL(Crt_StrCopy, pv, buf);
    GAME_VAR(uint32_t, ebx) = (uint32_t)pk[0];
    CALL(Memory_MoveBlock, local_c, pk, 6);
    if (idx == 2)
        Locale_CodePage = val;
    if (idx == 1)
        Locale_CollateId = val;
    if (CALL_CDECL(GAME_VAR(uint32_t, 0x5f0d78 + slot)) != 0) {
        GAME_VAR(uint32_t, ADDR(Locale_Categories) + slot) = old;
        CALL(Crt_Free, pv);
        GAME_VAR(uint32_t, ebx) = saved;
        Locale_CodePage = saved_ec;
        return 0;
    }
    if (old != ADDR(Locale_DefaultName))
        CALL(Crt_Free, old);
    return GAME_VAR(uint32_t, ADDR(Locale_Categories) + slot);
}
