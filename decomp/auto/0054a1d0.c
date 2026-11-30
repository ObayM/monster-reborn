#include "../decomp.h"

/* small-block pool allocator: sizes <= 16 come from a free-list pool, otherwise falls back to malloc */
GAME_FN(0x54a1d0, CDECLCALL, uint32_t, PoolAlloc_54a1d0, (uint32_t size)) {
    uint32_t cnt, idx;
    if ((GAME_VAR(uint8_t, 0xa4ee54) & 1) == 0) {
        GAME_VAR(uint8_t, 0xa4ee54) = (uint8_t)(GAME_VAR(uint8_t, 0xa4ee54) | 1);
        CALL_THIS(0x496610, 0xa4ee38);
        CALL_CDECL(0x5c387c, 0x54a2c0);
    }
    if (GAME_VAR(uint8_t, 0xa52e60) == 0) {
        CALL_THIS(0x496670, 0xa4ee38);
        if (GAME_VAR(uint8_t, 0xa52e60) == 0) {
            uint32_t p;
            int32_t i;
            GAME_VAR(uint32_t, 0xa4ee58) = 0x1000;
            i = 0;
            p = 0xa4ee5c;
            do {
                GAME_VAR(uint32_t, p) = (uint32_t)i;
                p += 4;
                i++;
            } while ((int32_t)p < 0xa52e5c);
            GAME_VAR(uint32_t, 0xa52e5c) = 0xa3ee38;
            GAME_VAR(uint8_t, 0xa52e60) = 1;
            GAME_VAR(uint32_t, 0xa52e64) = 0xa4ee38;
            CALL_CDECL(0x5c387c, 0x54a1c0);
        }
        CALL_THIS(0x496680, 0xa4ee38);
    }
    CALL_THIS(0x496670, 0xa4ee38);
    cnt = GAME_VAR(uint32_t, 0xa4ee58);
    if (cnt != 0 && size <= 0x10) {
        idx = GAME_VAR(uint32_t, 0xa4ee58 + cnt * 4);
        cnt--;
        GAME_VAR(uint32_t, 0xa4ee58) = cnt;
        CALL_THIS(0x496680, 0xa4ee38);
        return (idx << 4) + 0xa3ee38;
    }
    CALL_THIS(0x496680, 0xa4ee38);
    return CALL_CDECL(0x5c5b32, size);
}
