#include "../decomp.h"

GAME_FN(0x56a8e0, CDECLCALL, int32_t, Grave_CountType, (uint32_t player, int32_t value)) {
    uint32_t base = (player & 1) * 0xd44;
    int32_t count = 0;
    int32_t i = 0;
    uint32_t p;
    if (GAME_VAR(uint8_t, ADDR(Player_GraveCount) + base) == 0) {
        return 0;
    }
    p = ADDR(Player_Grave) + base;
    do {
        uint32_t r = CALL(Card_Type, (uint32_t)(GAME_VAR(uint16_t, p) & 0xfff));
        if ((uint16_t)r == (uint16_t)value) {
            count++;
        }
        i++;
        p += 4;
    } while (i < (int32_t)GAME_VAR(uint8_t, ADDR(Player_GraveCount) + base));
    return count;
}
