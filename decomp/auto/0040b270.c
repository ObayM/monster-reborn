#include "../cards.h"

/* Adds a number to the turns counted on the event's card, and shows the counter. */
GAME_FN(0x40b270, CDECLCALL, void, Command_AddCardCounter, (void)) {
    uint32_t player = EVENTS.current.player;
    uint32_t place = EVENTS.current.args[0];
    uint32_t count = EVENTS.current.args[1];

    if (PLACE_OF(player, place)->card.id == 0) {
        END_COMMAND();
        return;
    }

    switch (STATE & 0x7f) {
    case 0: {
        uint32_t *entry = (uint32_t *)(uintptr_t)CALL(CardViews_Get, player, place, 0);
        if (entry) {
            Place *spot = PLACE_OF(player, place);
            uint32_t turns = spot->turns + count;
            if (turns > 0xf) turns = 0xf;
            spot->turns = turns;
            FIELD(uint32_t, entry, 0x18) = 3;
            FIELD(uint32_t, entry, 0x1c) = 0x200;
        }
        NEXT_STEP();
        break;
    }
    case 1:
        if (CALL(CardViews_AnyMoving, Duel_CardViews) & 0xff) return;
        END_COMMAND();
        break;
    }
}
