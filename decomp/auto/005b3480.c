#include "../decomp.h"

/* Checks whether a card/object ID and its packed attribute bytes match the current selection state. */
static int sub_5b3480_matches(const uint8_t *param_1, uint32_t packed)
{
    uint16_t v = *(const uint16_t *)(param_1 + 2);
    return (uint8_t)packed == (uint8_t)(v & 1) &&
           (uint8_t)(packed >> 8) == (uint8_t)((v >> 1) & 0x1f);
}

GAME_FN(0x5b3480, CDECLCALL, uint32_t, sub_5b3480, (const uint8_t *param_1, const uint8_t *param_2)) {
    uint32_t id;
    uint32_t packed;
    int i;

    if (param_2 == NULL)
        return 0;

    id = CALL_CDECL(0x4022e0, (uint32_t)*(const uint16_t *)param_2) & 0xffff;

    if (id > 0x426) {
        if (id > 0x46f) {
            if (id != 0x486 && id != 0x609)
                return 0;
        } else {
            if (id >= 0x46e)
                goto check_zero;
            if (id == 0x42b)
                return 1;
            if (id != 0x437 && id != 0x446)
                return 0;
        }
    } else {
        if (id >= 0x425)
            return 1;

        if (id > 0x249) {
            if (id == 0x29f)
                return 1;
            if (id != 0x3ec && id != 0x3f1)
                return 0;
        } else if (id == 0x249) {
            for (i = 0; i < 2; i++) {
                packed = CALL_CDECL(0x583440, param_2, (uint32_t)i);
                if (sub_5b3480_matches(param_1, packed))
                    return 1;
            }
            return 0;
        } else {
            if (id != 0x53 && id != 0xdf && id != 0x1d4)
                return 0;
        }
    }

check_zero:
    packed = CALL_CDECL(0x583440, param_2, 0);
    return sub_5b3480_matches(param_1, packed) ? 1 : 0;
}
