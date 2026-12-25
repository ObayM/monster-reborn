#include "../cards.h"
#include "../types/std.h"

/* Turns a card on the table over: sound and animation first, its flags change once they are done */
GAME_FN(0x407c70, CDECLCALL, void, Command_FlipCard, (void)) {
    uint32_t current = Event_Current;   /* low half: whose event it is, high half: the place */
    uint32_t rest = Event_Arg2;         /* low half: 1 to turn it over, high half: 1 to show it */
    uint32_t player = (current >> 15) & 1;
    uint32_t place = current >> 16;
    uint32_t turn_over = rest & 0xffff;
    uint32_t show = rest >> 16;
    Place *card = PLACE_OF(player, place);

    if (card->card.id == 0) {
        END_COMMAND();
        return;
    }

    uint32_t state = Command_State;

    switch (state & 0x7f) {
    case 0:
        if (show != 0 && turn_over == 0) {
            uint8_t flags = FIELD(uint8_t, card, 6);
            CALL(Sound_CreateEventObject, player, 1 - (flags & 1));
            state = Command_State;
        }
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
        return;

    case 1: {
        /* wait until every animation on the duel screen has finished */
        uint8_t *field = (uint8_t *)DuelField_Instance;
        uint32_t entry = FIELD(uint32_t, field, 0x132c);
        while (entry != FIELD(uint32_t, field, 0x1330)) {
            void *animation = FIELD(void *, entry, 4);
            if ((VCALL(animation, 4) & 0xff) != 0) return;
            entry += 0x10;
        }

        uint8_t flags = FIELD(uint8_t, card, 6);
        uint32_t face_up = ((flags >> 1) & 1) ^ (turn_over & 0xff);
        uint32_t flip = (face_up << 24) | ((1 - (flags & 1)) << 16) | ((place & 0xff) << 8) | (player & 0xff);
        CALL(CardAnim_Start, 1, flip);
        if (show != 0 && turn_over != 0) {
            CALL(Place_SetFlag, player, place, 1, 1);
        }
        state = Command_State;
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
        return;
    }

    case 2: {
        uint16_t flags = card->flags;
        flags = (flags & 0xfffc) | ((flags & 1) ^ 1) | ((((flags >> 1) & 1) ^ (turn_over & 1)) << 1);
        card->flags = flags;
        if ((flags & 2) == 0 && turn_over != 0) {
            CALL(Monster_ResetFaceDown, player, place);
        }
        END_COMMAND();
        return;
    }
    }
}
