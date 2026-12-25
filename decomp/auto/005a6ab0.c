#include "../types/duel.h"

/* Snatch Steal: in every standby phase its controller's opponent gains 1000 life */
GAME_FN(0x5A6AB0, CDECLCALL, uint32_t, Standby_SnatchSteal, (uint32_t player)) {
    uint32_t controller = 1 - player;

    if (DUEL.list_step >= 5) {
        return 1;
    }

    for (;;) {
        uint32_t place = DUEL.list_step + PLACE_SPELL;
        uint32_t kind = PLACE_OF(controller, place)->card.id;

        if (CALL(Place_HasActive, controller, place, KIND_SNATCH_STEAL)) {
            CALL(Event_ShowEffect, controller, kind, place);
            CALL(Player_GainLife, player, 1000);
            DUEL.list_step++;
            return 0;
        }

        DUEL.list_step++;
        if (DUEL.list_step >= 5) {
            return 1;
        }
    }
}
