#include "../decomp.h"

/* a mark is an effect that stays after its card is gone */
GAME_FN(0x56da10, CDECLCALL, int32_t, Place_FindMark, (uint32_t side, int32_t idx, int32_t id)) {
    uint32_t p = side & 1;
    uint32_t off = (uint32_t)idx * 0x90 + p * 0xd44;
    int32_t i = 0;
    if (GAME_VAR(uint16_t, ADDR(Place_LinkCount) + off) == 0)
        return -1;
    uint32_t esi = ADDR(Place_LinkKind) + off;
    do {
        uint32_t t = GAME_VAR(uint8_t, esi) & 0xf;
        uint16_t cx = GAME_VAR(uint16_t, esi - 0x40);
        if (t == 3 || ((int32_t)t > 10 && (int32_t)t <= 13)) {
            uint32_t r = CALL(Card_Kind, (uint32_t)cx);
            if ((uint16_t)r == (uint16_t)id)
                return i;
        }
        i++;
        esi += 2;
    } while (i < (int32_t)GAME_VAR(uint16_t, ADDR(Place_LinkCount) + off));
    return -1;
}
