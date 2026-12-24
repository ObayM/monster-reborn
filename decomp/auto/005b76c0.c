#include "../decomp.h"

/* polls and advances a status state machine stored in globals 0xa579a0/0xa579a2 */
static void sub_5b76c0_toggleState(uint32_t state_cl) {
    uint32_t dx = ((state_cl + 1u) ^ state_cl) & 0xffu;
    uint16_t old = GAME_VAR(uint16_t, 0xa579a2);
    GAME_VAR(uint16_t, 0xa579a2) = (uint16_t)(old ^ (uint16_t)dx);
}

GAME_FN(0x5b76c0, CDECLCALL, uint32_t, sub_5b76c0_5b76c0, (void)) {
    uint8_t state = GAME_VAR(uint8_t, 0xa579a2);

    if (state == 0) {
        uint32_t arg = GAME_VAR(uint8_t, 0xa577fa) & 1u;
        if (CALL_CDECL(0x5b6690, arg) == 0) {
            uint32_t cur_state = GAME_VAR(uint8_t, 0xa579a2);
            GAME_VAR(uint16_t, 0xa579a0) =
                (uint16_t)(GAME_VAR(uint16_t, 0xa579a0) & 0x00ffu);
            sub_5b76c0_toggleState(cur_state);
        }
        return 0;
    }

    if (state == 1) {
        if ((GAME_VAR(uint16_t, 0xa579a0) & 0xff00u) <= 0x400u) {
            for (;;) {
                uint32_t cur_x = GAME_VAR(uint16_t, 0xa579a0);
                uint32_t high = (cur_x >> 8) & 0xffu;
                uint32_t arg = GAME_VAR(uint8_t, 0xa577fa) & 1u;

                if (CALL_CDECL(0x5b77f0, arg, high, 0) != 0)
                    return 0;

                cur_x = GAME_VAR(uint16_t, 0xa579a0);
                uint32_t new_high = (cur_x & 0xff00u) + 0x100u;
                uint32_t low = cur_x & 0xffu;
                uint16_t new_x = (uint16_t)((new_high ^ low) & 0xffffu);
                GAME_VAR(uint16_t, 0xa579a0) = new_x;

                if ((GAME_VAR(uint16_t, 0xa579a0) & 0xff00u) > 0x400u)
                    break;
            }
            sub_5b76c0_toggleState((uint32_t)GAME_VAR(uint8_t, 0xa579a2));
        } else {
            sub_5b76c0_toggleState((uint32_t)state);
        }
        return 0;
    }

    if (state == 2) {
        uint32_t arg = GAME_VAR(uint8_t, 0xa577fa) & 1u;
        if (CALL_CDECL(0x5b6690, arg) == 0) {
            uint32_t cur_state = GAME_VAR(uint8_t, 0xa579a2);
            sub_5b76c0_toggleState(cur_state);
        }
        return 0;
    }

    return 1;
}
