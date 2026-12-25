#include "../decomp.h"

/* validates a card/state combination against the current global state table */
GAME_FN(0x5801c0, CDECLCALL, uint32_t, sub_5801c0, (uint8_t *param_1, uint32_t param_2, uint32_t param_3)) {
    uint8_t *self = param_1;
    uint16_t flags;

    (void)param_2;

    if (param_3 != 0)
        return 0;

    flags = *(uint16_t *)(self + 2);
    if ((flags & 0xfc0) != 0x540)
        return 0;

    if (CALL(Player_CanSpecialSummon, (uint32_t)(flags & 1)) == 0)
        return 0;

    {
        uint32_t state = GAME_VAR(uint32_t, Trigger_State);
        int32_t count = (int32_t)((state >> 8) & 0x7f);
        int32_t hits = 0;
        int32_t i;

        if (count <= 0)
            return 0;

        for (i = 0; i < count; ++i) {
            uint32_t entry;

            if ((&GAME_VAR(uint8_t, Trigger_Kinds))[i] != 0x15)
                continue;

            entry = (&GAME_VAR(uint32_t, Trigger_Places))[i];
            if ((entry & 0x8000) != 0 &&
                (entry & 0x4000) != 0 &&
                (entry & 0x3c0000) == 0x380000) {
                ++hits;
            }
        }

        if (hits != 1)
            return 0;
    }

    {
        uint32_t value = (uint32_t)*(uint16_t *)(self + 0x10) |
                         ((uint32_t)*(uint16_t *)(self + 0x12) << 16);
        uint32_t found;
        uint32_t side_result;
        uint16_t *card;

        if ((value & 0x8000) == 0 ||
            (value & 0x4000) == 0 ||
            (value & 0x3c0000) != 0x380000) {
            return 0;
        }

        found = CALL(Card_FindLocation, value & 0xff);
        side_result = CALL(Field_FindFreeZone, (value >> 8) & 1);

        if ((int32_t)side_result < 0)
            return 0;

        if (((found >> 8) & 0xff) != 0x0e)
            return 0;

        card = (uint16_t *)CALL(Card_At, found & 0xff, 0x0e, found >> 16);

        if (CALL(Card_IsMonster, (uint32_t)(*card & 0xfff)) == 0)
            return 0;

        if (CALL(Card_CanBeRevived, card) == 0)
            return 0;

        if (CALL(Card_IsToon, (uint32_t)(*card & 0xfff)) != 0) {
            if (CALL(Player_HasToonWorld, (uint32_t)(*(uint8_t *)(self + 2) & 1)) == 0)
                return 0;
        }

        return 1;
    }
}
