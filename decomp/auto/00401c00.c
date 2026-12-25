#include "../decomp.h"

GAME_FN(0x401c00, STDCALL, uint32_t, Session_OnSearchMessage, (uint8_t *ctx, uint32_t param2, uint32_t code, uint8_t *data)) {
    if (code == 0xffff0003) {
        if (FIELD(uint32_t, data, 4) == FIELD(uint32_t, ctx, 0x274)) {
            CALL(Session_Reset, ctx, FIELD(uint32_t, ctx, 0x34));
        }
    } else if (code == 0xffff0005) {
        FIELD(uint32_t, ctx, 0x28c) = FIELD(uint32_t, data, 0xc);
        return 0;
    } else if (code == 0xffff000b) {
        CALL(Session_AddHost, ctx, data);
        return 0;
    }
    return 0;
}
