#include "../types/duel.h"

static void AdvanceListSlot(void)
{
    uint32_t state = Duel_ListState;
    uint32_t step = (((state & 0xff00) + 0x100) ^ state) & 0x7f00;
    *(uint16_t *)&Duel_ListState ^= (uint16_t)step;
}

GAME_FN(0x5a6340, CDECLCALL, uint32_t, Standby_DancingFairy, (uint32_t player)) {
    if ((Duel_ListState & 0x7f00) > 0x400) {
        return 1;
    }

    for (;;) {
        uint32_t slot = (Duel_ListState >> 8) & 0x7f;
        Place *place = PLACE_OF(player, slot);
        uint32_t kind = place->card.id;

        if (CALL(Place_HasActive, player, slot, KIND_DANCING_FAIRY) != 0 && place->defense) {
            CALL(Event_ShowEffect, player, kind, slot);
            CALL(Player_GainLife, player, 1000);
            AdvanceListSlot();
            return 0;
        }

        AdvanceListSlot();
        if ((Duel_ListState & 0x7f00) > 0x400) {
            return 1;
        }
    }
}
