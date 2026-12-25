#include "../decomp.h"

/* active cards of this kind that have counted fewer than limit turns: the five spell zones and the
 * field card, face up, not negated and not in use on the chain */
GAME_FN(0x569b30, CDECLCALL, int32_t, Field_CountActiveBelow, (uint32_t player, int32_t id, int32_t limit)) {
    int32_t count = 0;
    uint8_t *place = (uint8_t *)(ADDR(SpellPlace_Card) + (player & 1) * 0xd44);
    for (int i = 6; i != 0; i--, place += 0x90) {
        uint32_t word = *(uint32_t *)place;
        uint32_t card_id = word & 0xfff;
        if (card_id == 0) continue;
        if ((uint16_t)CALL(Card_Kind, card_id) != (uint16_t)id) continue;
        {
            /* face_up (flags bit 1), and neither negated (state bit 5) nor in_use (state bit 1) */
            uint32_t state = *(uint32_t *)(place + 0x8c);
            uint32_t flags = place[6];
            if ((((flags >> 1) & ~(state >> 5) & ~(state >> 1)) & 1) == 0) continue;
        }
        word = *(uint32_t *)place;
        /* the card's serial number, Card_Serial(word) */
        if (CALL(Card_IsProhibited, card_id, ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2) != 0) continue;
        /* turns counted by the card's own effect so far */
        if ((int32_t)((place[6] >> 2) & 0xf) < limit) count++;
    }
    return count;
}
