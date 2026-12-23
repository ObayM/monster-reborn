#include "../decomp.h"

/* selects and dispatches an event based on a global flag and card values */
GAME_FN(0x403800, CDECLCALL, void, sub_403800, (uint32_t param_1, uint32_t param_2)) {
    uint16_t v;

    if (param_1 == ((~GAME_VAR(uint8_t, 0xa54e5c)) & 1)) {
        uint32_t id = CALL_CDECL(0x402460, param_2);
        v = (uint16_t)CALL_CDECL(0x4027b0, id);
        if (v < 2000) return;

        id = CALL_CDECL(0x402460, param_2);
        v = (uint16_t)CALL_CDECL(0x4026c0, id);
        if (v <= 4) return;

        {
            uint32_t obj = CALL_CDECL(0x54a1d0, 0xbc);
            if (obj != 0) {
                uint32_t res = CALL_THIS(0x4166f0, (uint8_t *)obj, 0x5eb590, 0x10000058, 1);
                CALL_CDECL(0x44bad0, res);
            } else {
                CALL_CDECL(0x44bad0, 0);
            }
        }
    } else {
        uint32_t id = CALL_CDECL(0x402460, param_2);
        v = (uint16_t)CALL_CDECL(0x4027b0, id);
        if (v < 0x960) return;

        {
            uint32_t obj = CALL_CDECL(0x54a1d0, 0x18);
            if (obj != 0) {
                CALL_THIS(0x45cf80, (void *)obj, 1);
                FIELD(uint32_t, obj, 0x10) = 0x10000036;
                FIELD(uint32_t, obj, 0x14) = 0;
                FIELD(uint32_t, obj, 0x00) = 0x5da3fc;
                CALL_CDECL(0x5c03d0, 0x10000036, 0);
                CALL_CDECL(0x44bad0, obj);
            } else {
                CALL_CDECL(0x44bad0, 0);
            }
        }
    }
}
