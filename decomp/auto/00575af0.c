#include "../cards.h"

/* Sends a card from the hand to the graveyard, unless Dark Magician of Chaos on the table banishes it instead */
GAME_FN(0x575af0, CDECLCALL, void, Hand_SendToGrave, (uint32_t player, uint32_t *card, uint32_t how)) {
    if (CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS) != 0) {
        CALL(Card_Banish, player, card, how);
        return;
    }
    uint32_t word = *card;
    uint32_t owner = word >> 12 & 1;
    send_message(EVENT_MOVE_CARD, SERIAL(word) << 8 | (player & 1) | PLACE_HAND * 2, owner | 0x11c, how);

    uint32_t id = KIND(*(uint16_t *)card & 0xfff);
    int queue = 0;
    if (id > KIND_MINAR) {
        queue = id == KIND_SWORD_OF_DEEP_SEATED || id == KIND_BEAST_OF_GILFER;
    } else if (id == KIND_MINAR || id == KIND_BROWW_HUNTSMAN_OF_DARK_WORLD) {
        queue = (how & 1) != 0 && (*card >> 12 & 1) == player;
    } else if (id == KIND_WINGED_SAGE_FALCOS) {
        queue = 1;
    }
    if (queue) {
        word = *card;
        CALL(Effect_Queue, ((word & 0xfffff7c9) << 0x13) | (word & 0xfff) | 0x3e4e0000, SERIAL(word), 0);
    }

    CALL(Field_CountCoffinSeller, *card >> 12 & 1, 1);

    word = *card;
    CALL(Trigger_Post, TURN_OF, 0x1f, SERIAL(word) | (how & 1) << 16);
}
