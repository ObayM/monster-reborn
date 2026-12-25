#include "../decomp.h"

GAME_FN(0x58ee30, CDECLCALL, uint32_t, Run_BurningLand, (void *param))
{
    uint32_t result = 0;

    if ((FIELD(uint8_t, param, 4) & 4) == 0) {
        uint32_t w = FIELD(uint16_t, param, 2);
        uint32_t field = (w >> 1) & 0x1f;
        uint32_t bit = w & 1;
        uint32_t index = field * 0x24 + bit * 0x351;
        uint32_t value = FIELD(uint32_t, (void *)ADDR(Place_Card), index * 4) & 0xfff;

        if ((uint16_t)value == FIELD(uint16_t, param, 0)) {
            result = CALL(Field_DestroyBy, param, 0x04000400u) & 0xffff0000u;
        }
    }

    return result;
}
