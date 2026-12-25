#include "../decomp.h"

GAME_FN(0x56c510, CDECLCALL, uint32_t, Place_CanBeTargeted, (uint32_t side, int32_t idx)) {
    uint32_t off = (side & 1) * 0xd44 + (uint32_t)idx * 0x90;
    if ((GAME_VAR(uint32_t, ADDR(Place_Card) + off) & 0xfff) == 0) {
        return 0;
    }
    if ((GAME_VAR(uint8_t, ADDR(Place_Flags) + off) & 2) && idx < 5) {
        if (CALL(Field_CountActiveBoth, 0x2e4) != 0) {
            int16_t r = (int16_t)CALL(Monster_Race, side, (uint32_t)idx);
            return r != 1;
        }
    }
    return 1;
}
