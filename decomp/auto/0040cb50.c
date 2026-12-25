#include "../types/cursor.h"

/* collects the pick flags for one entry of the card selection */
GAME_FN(0x40cb50, CDECLCALL, uint32_t, Selection_BuildEntryFlags, (uint32_t idx)) {
    Card *card = &SELECTION.cards[idx];
    uint32_t reason = SELECTION.marks[idx].reason & 0x1f;
    uint32_t flags = reason;

    if (CALL(Card_IsMonster, card->id) && (reason == 0x10 || reason == 4)) {
        if (CALL(Card_CanBeRevived, card) == 0)
            flags |= 0x40;
        uint32_t where = (card->word >> 19) & 3;
        if (where == 1)
            flags |= 0x100;
        else if (where == 2)
            flags |= 0x80;
    }
    if (reason == 0x10) {
        uint32_t spot = CALL(Card_FindLocation, Card_Serial(card->word));
        if ((spot >> 8 & 0xff) == PLACE_BANISHED) {
            /* the index runs over both players' banished_how arrays, one Player apart in halfwords */
            uint32_t index = (spot >> 16) + sizeof(Player) / 2 * (spot & 1);
            uint8_t how = *(uint8_t *)(ADDR(Player_BanishedHow) + index * 2);
            if (how == 0x40) {
                flags |= 0x200;
            } else if (how == 0x80) {
                flags = (flags & 0x1f) | 0x400;
            }
        }
    }
    if ((~Duel_Seats & 1) == card->owner)
        return flags | 0x800;
    return flags & ~0x800u;
}
