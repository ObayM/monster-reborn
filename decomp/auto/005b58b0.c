#include "../decomp.h"

GAME_FN(0x5b58b0, CDECLCALL, uint32_t, sub_5b58b0, (uint8_t *obj)) {
    uint32_t u = obj[2] & 1u;
    uint8_t *table = &GAME_VAR(uint8_t, Player_HandCount);
    uint8_t state = table[(1u - u) * 0xD44u];

    if (state < 2u) {
        return 0;
    }

    if ((int32_t)CALL(Slot_CardScan, 1u - u) >= 0) {
        return 1;
    }

    uint32_t u2 = obj[2] & 1u;
    return CALL(Field_CountActive, u2, 0x40eu) != 0;
}
