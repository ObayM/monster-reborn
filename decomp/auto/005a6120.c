#include "../decomp.h"

/* scans slots from the current index in the 0xa57800 state word; the first slot passing the checks is processed and 0 is returned, else 1 */
static void AdvanceSlot_5a6120(void) {
    uint32_t g = GAME_VAR(uint32_t, 0xa57800);
    uint32_t d = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
    GAME_VAR(uint16_t, 0xa57800) ^= (uint16_t)d;
}

GAME_FN(0x5a6120, CDECLCALL, uint32_t, sub_5a6120, (uint32_t param)) {
    while ((GAME_VAR(uint32_t, 0xa57800) & 0x7f00) <= 0x400) {
        uint32_t idx = (GAME_VAR(uint32_t, 0xa57800) >> 8) & 0x7f;
        uint32_t off = (param & 1) * 0xd44 + idx * 0x90;
        uint32_t val = GAME_VAR(uint32_t, Place_Card + off) & 0xfff;
        if (CALL(Place_HasActive, param, idx, 0x459) != 0) {
            if (CALL(Field_CountMonsters, param) == 1) {
                CALL(sub_578390, param, val, idx);
                if ((GAME_VAR(uint8_t, Place_Flags + off) & 1) == 0) {
                    CALL(sub_575190, param, idx, 0, 0, 0);
                }
                CALL(Flags_CheckAndUpdate, param, idx, 0x11, 1);
                AdvanceSlot_5a6120();
                return 0;
            }
        }
        AdvanceSlot_5a6120();
    }
    return 1;
}
