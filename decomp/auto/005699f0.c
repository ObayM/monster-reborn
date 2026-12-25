#include "../types/duel.h"

/* counts how many face up copies of one card kind the player has on the table, leaving out one place */
GAME_FN(0x5699f0, CDECLCALL, int32_t, Field_CountFaceUpExcept, (uint32_t player, uint32_t kind, int32_t skip)) {
    int32_t count = 0;
    int32_t place;
    uint32_t cardId = CALL(Card_FromKind, kind);
    uint16_t type = (uint16_t)CALL(Card_Type, cardId);

    if (type < TYPE_TRAP) {
        /* the flags byte of each monster place, its card word lies 6 bytes below */
        uint8_t *flags = (uint8_t *)(ADDR(Place_Flags) + (player & 1) * 0xd44);
        for (place = 0; place < PLACE_SPELL; place++) {
            uint32_t id = FIELD(uint32_t, flags, -6) & 0xfff;
            if (id != 0 && place != skip) {
                uint16_t spotKind = (uint16_t)CALL(Card_Kind, id);
                if (spotKind == (uint16_t)kind && (*flags & 2) != 0) {
                    count++;
                }
            }
            flags += 0x90;
        }
        return count;
    }
    {
        /* the flags byte of each spell and field place */
        uint8_t *flags = (uint8_t *)(ADDR(SpellPlace_Flags) + (player & 1) * 0xd44);
        for (place = PLACE_SPELL; place <= PLACE_FIELD; place++) {
            uint32_t id = FIELD(uint32_t, flags, -6) & 0xfff;
            if (id != 0 && place != skip) {
                uint16_t spotKind = (uint16_t)CALL(Card_Kind, id);
                /* bit 1 of the state 0x80 bytes ahead: the card's effect is not on the chain */
                if (spotKind == (uint16_t)kind && (*flags & 2) != 0 && (flags[0x86] & 2) == 0) {
                    count++;
                }
            }
            flags += 0x90;
        }
    }
    return count;
}
