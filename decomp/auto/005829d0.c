#include "../decomp.h"

GAME_FN(0x5829d0, CDECLCALL, uint32_t, CanUse_ChosenOne, (uint8_t *self, uint32_t unused, uint32_t flag)) {
    uint32_t slot;
    uint32_t count;
    uint32_t i;
    int32_t missing = 0; /* ebp */
    uint32_t present = 0; /* [esp+0x10] local */

    slot = self[2] & 1;
    if (CALL(Field_CountFreeZones, slot) == 0) return 0;

    slot = self[2] & 1;
    if (CALL(Player_CanSpecialSummon, slot) == 0) return 0;

    slot = self[2] & 1;
    count = *(uint8_t *)(ADDR(Player_HandCount) + slot * 0xd44u);
    if (count != 0) {
        i = 0;
        do {
            uint32_t val = *(uint16_t *)(ADDR(Player_Hand) + i * 4u + slot * 0xd44u) & 0xfff;
            if (CALL(Card_IsMonster, val) == 0) {
                missing++;
            } else {
                uint32_t s = self[2] & 1;
                if (CALL(Player_CanSummonSpecially, s, val) != 0) {
                    present++;
                }
            }
            i++;
            slot = self[2] & 1;
            count = *(uint8_t *)(ADDR(Player_HandCount) + slot * 0xd44u);
        } while ((int32_t)i < (int32_t)count);
    }

    if (flag != 0 && missing != 0) missing--;
    if (present == 0) return 0;
    return (missing >= 2) ? 1u : 0u;
}
