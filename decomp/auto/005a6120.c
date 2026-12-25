#include "../types/duel.h"

static void AdvanceListSlot(void)
{
    uint32_t state = Duel_ListState;
    uint32_t step = (((state & 0xff00) + 0x100) ^ state) & 0x7f00;
    *(uint16_t *)&Duel_ListState ^= (uint16_t)step;
}

GAME_FN(0x5a6120, CDECLCALL, uint32_t, Standby_AxeDragonute, (uint32_t player)) {
    while ((Duel_ListState & 0x7f00) <= 0x400) {
        uint32_t slot = (Duel_ListState >> 8) & 0x7f;
        Place *place = PLACE_OF(player, slot);
        uint32_t kind = place->card.id;

        if (CALL(Place_HasActive, player, slot, KIND_AXE_DRAGONUTE) != 0 && CALL(Field_CountMonsters, player) == 1) {
            CALL(Event_ShowEffect, player, kind, slot);
            if (!place->defense) {
                CALL(Monster_SwitchPositionBy, player, slot, 0, 0, 0);
            }
            CALL(Place_ChangeFlag, player, slot, PLACE_FLAG_POSITION_LOCKED, 1);
            AdvanceListSlot();
            return 0;
        }
        AdvanceListSlot();
    }
    return 1;
}
