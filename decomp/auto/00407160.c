#include "../cards.h"
#include "../types/std.h"

/* Shows the grave card the event names: if it isn't the grave's top card yet, brings it there and animates the pile */
static void animate_grave_top(uint32_t player, uint32_t id)
{
    uint32_t pile = CALL(CardViews_GetPile, player, PLACE_GRAVE);
    CALL(Pile_StartNewTop, pile, id);
    void *field_pile = (uint8_t *)DuelField_Instance + 0x3c;
    VCALL(field_pile, 0x24, id);
}

GAME_FN(0x407160, CDECLCALL, void, Command_ShowGraveCard, (void)) {
    uint32_t player = PLAYER;
    uint32_t id = CALL(Card_FromKind, Event_Arg1) & 0xffff;
    uint32_t serial = Event_Arg2 & 0xffff;
    uint32_t state = STEP;

    if (state == 0) {
        if (serial != 0) {
            Player *self = PLAYER_OF(player);
            if (Card_Serial(self->grave[self->grave_count - 1].word) != serial) {
                CALL(Grave_BringSerialToTop, player, serial);
                CALL(Sound_PlayMenu, 7);
                animate_grave_top(player, id);
            }
        } else {
            uint32_t pile = CALL(CardViews_GetPile, player, PLACE_GRAVE);
            if (FIELD(uint32_t, pile, 0x10) != id) {
                CALL(Grave_BringToTop, player, id);
                CALL(Sound_PlayMenu, 7);
                animate_grave_top(player, id);
            }
        }
        NEXT_STEP();
    } else if (state != 1) {
        return;
    }

    if ((CALL(CardViews_AnyMoving, Duel_CardViews) & 0xff) == 0)
        END_COMMAND();
}
