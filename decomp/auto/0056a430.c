#include "../decomp.h"

GAME_FN(0x56a430, CDECLCALL, uint32_t, Field_HasRoomForSpell, (uint32_t param_1, uint32_t param_2)) {
    uint16_t r = (uint16_t)CALL(Card_SpellIcon, param_2);
    if (r != 2) {
        uint32_t side = param_1 & 1;
        uint32_t *p = (uint32_t *)(ADDR(SpellPlace_Card) + side * 3396);
        int32_t i = 5;
        while ((*p & 0xfff) != 0) {
            i++;
            p = (uint32_t *)((uint8_t *)p + 0x90);
            if (i >= 10) {
                return 0;
            }
        }
    }
    return 1;
}
