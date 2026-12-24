#include "../decomp.h"

/* one of the handlers for a 2D grid entry; dispatches based on game mode and flags */
GAME_FN(0x5754a0, CDECLCALL, void, sub_5754a0, (uint32_t side, int32_t idx, uint32_t param_3)) {
    uint32_t r = CALL_CDECL(0x5699c0, 0x47f);
    uint32_t bits = CALL_CDECL(0x4025d0, param_3);
    int32_t rIsZero = (r == 0);
    uint32_t off;

    if ((uint16_t)bits == 0x16 && CALL_CDECL(0x56c460, side, idx) != 0)
        return;

    off = (side & 1) * 0xd44 + (uint32_t)idx * 0x90;

    if (rIsZero) {
        uint16_t w = *(uint16_t *)(0xa55d7a + off);
        if (w & 2) {
            if (w & 1) {
                CALL_CDECL(0x574f70, side, idx, 0, param_3);
                return;
            }
            CALL_CDECL(0x575190, side, idx, 1, 0, param_3);
            return;
        }
    }

    if ((*(uint8_t *)(0xa55d7a + off) & 1) == 0) {
        CALL_CDECL(0x575190, side, idx, 0, 0, param_3);
    }
}
