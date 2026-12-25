#include "../cards.h"

/* Event command: the top card of a graveyard is put down in a spell zone */
GAME_FN(0x4072b0, CDECLCALL, void, Command_GraveCardToSpell, (void)) {
    uint32_t player = PLAYER;
    uint32_t id = CALL(Card_FromKind, ARG(1)) & 0xffff;
    uint32_t args = Event_Arg2;
    uint32_t target = args & 0xff;
    uint32_t slot = (args >> 8) & 0xff;

    switch (STEP) {
    case 0: {
        void *pile = (void *)CALL(CardViews_GetPile, player, PLACE_GRAVE);
        if (FIELD(uint32_t, pile, 0x10) != id) {
            CALL(Grave_BringToTop, player, id);
            CALL(Sound_PlayMenu, 7);
            pile = (void *)CALL(CardViews_GetPile, player, PLACE_GRAVE);
            CALL(Pile_StartNewTop, pile, id);
        }
        NEXT_STEP();
        return;
    }
    case 1:
        if ((CALL(CardViews_AnyMoving, Duel_CardViews) & 0xff) == 0) {
            uint32_t grave_count = PLAYER_OF(player)->grave_count;
            CALL(Grave_TakeAt, player, grave_count - 1, &Moving_Card);
            uint16_t from = SPOT(player, PLACE_GRAVE, 1) | 0x8000;
            uint16_t to = SPOT(target, PLACE_SPELL, slot % 5) | 0x8000;
            show_move(Moving_Card, from, to);
            NEXT_STEP();
        }
        return;
    case 2:
        CALL(Place_PutSpell, target, slot, &Moving_Card, 1);
        END_COMMAND();
    }
}
