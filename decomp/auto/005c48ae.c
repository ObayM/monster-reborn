#include "../decomp.h"

/* Parses a string for slot idx, installs it in the per-slot table, and calls the slot's callback; rolls back if it fails */
GAME_FN(0x5c48ae, CDECLCALL, uint32_t, sub_5c48ae, (int32_t idx, uint32_t arg)) {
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
    uint32_t ebx = 0xa539d4 + (uint32_t)idx * 4;

    if (CALL_CDECL(0x5c4a82, arg, buf, pk, &val, idx) == 0)
        return 0;
    pv = CALL_CDECL(0x5c5b32, CALL_CDECL(0x5c6070, buf) + 1);
    if (pv == 0)
        return 0;
    old = GAME_VAR(uint32_t, 0x5f0d74 + slot);
    saved = GAME_VAR(uint32_t, ebx);
    local_c = 0xa53a14 + (uint32_t)idx * 6 * 1;
    CALL_CDECL(0x5c6110, tmp, local_c, 6);
    saved_ec = GAME_VAR(uint32_t, 0xa539ec);
    CALL_CDECL(0x5c91b0, pv, buf);
    GAME_VAR(uint32_t, 0x5f0d74 + slot) = pv;
    GAME_VAR(uint32_t, ebx) = (uint32_t)pk[0];
    CALL_CDECL(0x5c6110, local_c, pk, 6);
    if (idx == 2)
        GAME_VAR(uint32_t, 0xa539ec) = val;
    if (idx == 1)
        GAME_VAR(uint32_t, 0xa539f0) = val;
    if (CALL_CDECL(GAME_VAR(uint32_t, 0x5f0d78 + slot)) != 0) {
        GAME_VAR(uint32_t, 0x5f0d74 + slot) = old;
        CALL_CDECL(0x5c50aa, pv);
        GAME_VAR(uint32_t, ebx) = saved;
        GAME_VAR(uint32_t, 0xa539ec) = saved_ec;
        return 0;
    }
    if (old != 0x5f0c64)
        CALL_CDECL(0x5c50aa, old);
    return GAME_VAR(uint32_t, 0x5f0d74 + slot);
}
