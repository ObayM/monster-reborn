#include "../decomp.h"

/* checks a handle/entry and updates the global state flags; returns 1 if bit 2 of the state is clear */
GAME_FN(0x5c9756, STDCALL, uint32_t, sub_5c9756_5c9756, (uint32_t param_1)) {
    uint8_t buf[0x78];
    uint32_t h = CALL_CDECL(0x5c9aed, param_1);
    uint32_t flags = (GAME_VAR(uint32_t, 0xa53a44) != 0) ? 3u : 0x1001u;
    uint32_t r = CALL_STD(GAME_VAR(uint32_t, 0xa53a58), h, flags, buf, 0x78);
    if (r == 0) {
        GAME_VAR(uint32_t, 0xa53a50) = 0;
        return 1;
    }
    r = CALL_CDECL(0x5cdb20, GAME_VAR(uint32_t, 0xa53a48), buf);
    if (r == 0) {
        if (GAME_VAR(uint32_t, 0xa53a44) == 0) {
            if (CALL_CDECL(0x5c996f, h, 1) == 0) goto done;
        }
    } else {
        if (GAME_VAR(uint32_t, 0xa53a44) != 0) goto done;
        if (GAME_VAR(uint32_t, 0xa53a40) == 0) goto done;
        if (CALL_CDECL(0x5cdbf0, GAME_VAR(uint32_t, 0xa53a48), buf, GAME_VAR(uint32_t, 0xa53a40)) != 0) goto done;
        if (CALL_CDECL(0x5c996f, h, 0) == 0) goto done;
    }
    GAME_VAR(uint32_t, 0xa53a50) |= 4;
    GAME_VAR(uint32_t, 0xa53a54) = h;
    GAME_VAR(uint32_t, 0xa53a38) = h;
done:
    return (~GAME_VAR(uint32_t, 0xa53a50) >> 2) & 1;
}
