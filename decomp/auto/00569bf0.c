#include "../decomp.h"

GAME_FN(0x569bf0, CDECLCALL, uint32_t, Field_CountRace, (uint32_t param1, uint32_t param2)) {
    uint32_t count = 0;
    uint32_t i = 0;
    uint8_t *p = (uint8_t *)(ADDR(Place_Flags) + (param1 & 1) * 0xd44);
    do {
        if ((*p & 2) != 0) {
            uint32_t r = CALL(Monster_Race, param1, i);
            if ((uint16_t)r == (uint16_t)param2) {
                count++;
            }
        }
        i++;
        p += 0x90;
    } while ((int32_t)i < 5);
    return count;
}
