#include "../decomp.h"

GAME_FN(0x56cbd0, CDECLCALL, int32_t, Grave_CountKind, (uint32_t player, int32_t id)) {
    uint32_t off = (player & 1) * 0xd44;
    int32_t count = 0;
    int32_t i = 0;
    if (GAME_VAR(uint8_t, ADDR(Player_GraveCount) + off) == 0)
        return 0;
    do {
        uint16_t w = FIELD(uint16_t, (uint8_t *)ADDR(Player_Grave) + off, i * 4);
        uint16_t r = (uint16_t)CALL(Card_Kind, (uint32_t)(w & 0xfff));
        if (r == (uint16_t)id)
            count++;
        i++;
    } while (i < (int32_t)GAME_VAR(uint8_t, ADDR(Player_GraveCount) + off));
    return count;
}
