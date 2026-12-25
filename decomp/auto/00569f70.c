#include "../decomp.h"

GAME_FN(0x569f70, CDECLCALL, uint32_t, Zone_IsFree, (uint32_t side, int32_t idx)) {
    uint32_t a = side & 1;
    uint32_t off = a * 0x351 * 4 + (uint32_t)idx * 0x90;
    if ((GAME_VAR(uint32_t, ADDR(Place_Card) + off) & 0xfff) != 0) {
        return 0;
    }
    return CALL(Zone_IsUsable, side, idx) != 0;
}
