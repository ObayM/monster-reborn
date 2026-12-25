#include "../types/duel.h"

/* Every face-up Prohibition on the table drops the lasting mark naming the given card. */
GAME_FN(0x56ad50, CDECLCALL, void, Prohibition_ForgetCard, (const uint32_t *card_word)) {
    uint32_t value = *card_word;
    uint32_t serial = ((value >> 12) & 1) + (((value >> 24) & 0x7f) << 1);

    for (uint32_t player = 0; player < 2; player++) {
        uint32_t side = player & 1;
        int32_t link_offset = 0x168;    /* PLACE_SPELL * 0x48: the place counter, doubled it is the byte offset of a place's links */
        uint32_t place = PLACE_SPELL;
        uint8_t *state = (uint8_t *)ADDR(SpellPlace_State) + side * 0xd44;

        while (link_offset <= 0x2d0) {
            uint32_t kind = CALL(Card_Kind, (uint32_t)(*(uint16_t *)(state - 0x8c) & 0xfff));
            if ((uint16_t)kind == KIND_PROHIBITION) {
                uint32_t place_state = *(uint32_t *)state;
                uint32_t place_flags = (uint32_t)*(uint8_t *)(state - 0x86);
                /* face up, not on the chain, not used up */
                if ((((place_flags >> 1) & ~(place_state >> 5) & ~(place_state >> 1)) & 1) != 0) {
                    int32_t i = (int32_t)(uint32_t)*(uint16_t *)(state - 0x82) - 1;
                    if (i >= 0) {
                        uint8_t *link = (uint8_t *)ADDR(Place_LinkKind) + (uint32_t)link_offset * 2 + side * 0xd44 + (uint32_t)i * 2;
                        do {
                            if ((*link & 0x0f) == LINK_LASTING_MARK) {
                                uint32_t id = CALL(Card_FromKind, KIND_PROHIBITION);
                                if (*(uint16_t *)(link - 0x40) == (uint16_t)id) {
                                    if ((uint32_t)link[1] == serial) {
                                        CALL(Place_RemoveLink, player, place, (uint32_t)i);
                                    }
                                }
                            }
                            i--;
                            link -= 2;
                        } while (i >= 0);
                    }
                }
            }
            link_offset += 0x48;
            state += 0x90;
            place++;
        }
    }
}
