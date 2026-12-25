#include "../decomp.h"

GAME_FN(0x569720, CDECLCALL, int32_t, Field_FindFaceUpSpell, (uint32_t param_1, uint32_t param_2)) {
    uint32_t sel = param_1 & 1;
    uint8_t *p = (uint8_t *)(ADDR(SpellPlace_Flags) + sel * 0xd44);
    int32_t i = 5;

    do {
        uint16_t id = *(uint16_t *)(p - 6) & 0xfff;
        if (id != 0 && (p[0] & 2) != 0) {
            uint16_t got = (uint16_t)CALL(Card_Kind, (uint32_t)id);
            if (got == (uint16_t)param_2) {
                return i;
            }
        }
        i++;
        p += 0x90;
    } while (i <= 0xa);

    return -1;
}
