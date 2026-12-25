#include "../decomp.h"

GAME_FN(0x5a7800, CDECLCALL, uint32_t, Standby_JamBreedingMachine, (uint32_t param_1)) {
    uint32_t dat, c, side, side_off, field, idx, val, id, card;
    uint32_t *slotptr;

    dat = GAME_VAR(uint32_t, Duel_ListState);
    if ((dat & 0x7f00u) >= 0x500u)
        return 1;

    side = param_1 & 1u;
    side_off = side * 0xd44u;
    slotptr = (uint32_t *)((uint8_t *)guest_frame() + 0x14);
    *slotptr = side_off;

    for (;;) {
        field = (GAME_VAR(uint32_t, Duel_ListState) >> 8) & 0x7fu;
        idx = field + 5u;
        val = FIELD(uint32_t, (uint8_t *)Place_Card, side_off + idx * 0x90u) & 0xfffu;

        if (CALL(Place_HasActive, param_1, idx, 0x592) != 0 &&
            CALL(Player_CanSpecialSummonTokens, param_1) != 0 &&
            CALL(Field_CountFreeZones, param_1) != 0) {
            id = CALL(Card_FromKind, 0x783) & 0xfffu;
            card = id | (side << 12);
            *slotptr = card;
            CALL(Event_ShowEffect, param_1, val, idx);
            CALL(Summon_Special, param_1, (uint32_t)slotptr, 1, 0, 1, 0, 0);

            dat = GAME_VAR(uint32_t, Duel_ListState);
            c = (((dat & 0xff00u) + 0x100u) ^ dat) & 0x7f00u;
            GAME_VAR(uint32_t, Duel_ListState) = dat ^ c;
            return 0;
        }

        dat = GAME_VAR(uint32_t, Duel_ListState);
        c = (((dat & 0xff00u) + 0x100u) ^ dat) & 0x7f00u;
        GAME_VAR(uint32_t, Duel_ListState) = dat ^ c;
        if ((GAME_VAR(uint32_t, Duel_ListState) & 0x7f00u) >= 0x500u)
            return 1;
    }
}
