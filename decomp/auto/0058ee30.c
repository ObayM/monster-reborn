#include "../decomp.h"

/* validates a 16-bit id against a table entry and triggers an action; the low half of the return is always zero */
GAME_FN(0x58ee30, CDECLCALL, uint32_t, sub_58ee30_58ee30, (void *param))
{
    uint32_t result = 0;

    if ((FIELD(uint8_t, param, 4) & 4) == 0) {
        uint32_t w = FIELD(uint16_t, param, 2);
        uint32_t field = (w >> 1) & 0x1f;
        uint32_t bit = w & 1;
        uint32_t index = field * 0x24 + bit * 0x351;
        uint32_t value = FIELD(uint32_t, (void *)0xa55d74u, index * 4) & 0xfff;

        if ((uint16_t)value == FIELD(uint16_t, param, 0)) {
            result = CALL_CDECL(0x576940, param, 0x04000400u) & 0xffff0000u;
        }
    }

    return result;
}
