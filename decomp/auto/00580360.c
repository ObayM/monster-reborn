#include "../decomp.h"

/* checks whether a slot's active-entry table contains an invalid entry */
GAME_FN(0x580360, CDECLCALL, uint32_t, CheckSlotEntries_580360, (uint32_t param)) {
    uint32_t a;
    uint32_t i;
    uint32_t count;
    uint32_t v;
    uint32_t w;

    a = *(volatile uint8_t *)(param + 2) & 1u;
    if (CALL(Field_CountFreeZones, a) == 0) {
        return 0;
    }

    a = *(volatile uint8_t *)(param + 2) & 1u;
    if (CALL(Player_CanSpecialSummon, a) == 0) {
        return 0;
    }

    if ((int32_t)CALL(Field_CountActiveBoth, 0x2e4u) <= 0) {
        return 0;
    }

    a = *(volatile uint8_t *)(param + 2) & 1u;
    count = *(volatile uint8_t *)(Player_HandCount + 0xd44u * a);
    if (count == 0) {
        return 0;
    }

    i = 0;
    for (;;) {
        a = *(volatile uint8_t *)(param + 2) & 1u;
        w = *(volatile uint16_t *)(Player_Hand + 4u * (i + 0x351u * a));
        v = w & 0xfffu;

        if ((CALL(Card_Type, v) & 0xffffu) == 1u) {
            if (CALL(Card_IsSpecialSummonOnly, v) == 0) {
                return 1;
            }
        }

        i++;
        a = *(volatile uint8_t *)(param + 2) & 1u;
        count = *(volatile uint8_t *)(Player_HandCount + 0xd44u * a);
        if ((int32_t)i >= (int32_t)count) {
            break;
        }
    }

    return 0;
}
