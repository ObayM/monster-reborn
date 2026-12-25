#include "../decomp.h"

/* scans both players' 5 board slots, validates each occupied slot and updates its flags */
GAME_FN(0x589860, CDECLCALL, uint16_t, Board_ValidateSlots, (uint8_t *state)) {
    if ((state[4] & 4) != 0) {
        return 0;
    }
    uint32_t outer = 0;
    do {
        uint32_t side = (outer == 0) ? (uint32_t)(state[2] & 1)
                                     : 1u - (uint32_t)(state[2] & 1);
        uint32_t base = Place_Flags + (side & 1) * 0xd44;
        for (int32_t slot = 0; slot < 5; slot++) {
            uint8_t *p = (uint8_t *)(uintptr_t)(base + (uint32_t)slot * 0x90);
            if ((*(uint32_t *)(p - 6) & 0xfff) != 0) {
                uint16_t w = *(uint16_t *)p;
                uint32_t flag = ((w & 1) != 0 && (w & 2) == 0) ? 1u : 0u;
                if (CALL(Effect_SwitchPosition, state, side, (uint32_t)slot, flag, 1) != 0) {
                    CALL(Place_ChangeFlag, side, (uint32_t)slot, 0x11, 1);
                }
            }
        }
        outer = outer + 1;
    } while ((int32_t)outer < 2);
    return 0;
}
