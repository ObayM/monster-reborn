#include "../decomp.h"

/* Handles a state/response action based on a flag byte and global mode. */
GAME_FN(0x58e2f0, CDECLCALL, uint16_t, sub_58e2f0, (uint8_t *param))
{
    uint32_t bit;
    uint32_t id;
    uint32_t slot;
    uint8_t state;

    if ((param[4] & 4) != 0) {
        return 0;
    }

    bit = param[2] & 1;
    if (CALL(Player_CanSpecialSummon, bit) == 0) {
        return 0;
    }

    state = GAME_VAR(uint8_t, Ask_RunStep);
    if (state == 0x7e) {
        CALL(Trigger_Release);
        return 0;
    }

    if (state != 0x7f) {
        if (state == 0x80) {
            CALL(Trigger_Hold);
            return 0x7f;
        }
        return 0;
    }

    if (CALL(Field_CountFreeZones, bit) == 0) {
        return 0x7e;
    }

    id = CALL(Card_FromKind, 0x781);
    slot = (bit << 12) | (id & 0xfff);

    CALL(Summon_Special, bit, (uint32_t)&slot, 1, 1, 1, 0, 0, 0x781);
    return 0x7f;
}
