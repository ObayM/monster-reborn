#include "../cards.h"

/* Skull Archfiend of Lightning: during the standby phase its controller pays 300 life points for it */
GAME_FN(0x5a6030, CDECLCALL, uint32_t, Standby_SkullArchfiend, (uint32_t player))
{
    if (ENDING > 4)
        return 1;

    for (;;) {
        uint32_t place = ENDING;
        uint32_t kind = PLACE_OF(player, place)->card.id;
        uint32_t pays = CALL(Place_HasActive, player, place, KIND_SKULL_ARCHFIEND_OF_LIGHTNING) != 0;

        if (pays) {
            CALL(Event_ShowEffect, player, kind, place);
            CALL(Player_TakeDamage, player, 300);
        }

        /* on to the next place on the list */
        uint32_t state = Duel_ListState;
        uint32_t mask = (((state & 0xff00) + 0x100) ^ state) & 0x7f00;
        Duel_ListState = state ^ mask;

        if (pays)
            return 0;
        if (ENDING > 4)
            return 1;
    }
}
