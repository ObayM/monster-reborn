#include "../types/duel.h"

typedef struct CardRef {
    uint16_t id;      /* 0x00 */
    uint16_t flags;   /* 0x02 */
    uint8_t  flags4;  /* 0x04 */
} CardRef;
_Static_assert(offsetof(CardRef, id) == 0 && offsetof(CardRef, flags) == 2 && offsetof(CardRef, flags4) == 4, "CardRef");

/* checks whether a card can be played onto a place of the given player */
GAME_FN(0x576200, CDECLCALL, uint32_t, Card_CanPlay,
        (CardRef *card, uint32_t player, int32_t place, int32_t mode)) {
    Place *spot = PLACE_OF(player, place);
    uint32_t target_id = spot->card.id;
    if (target_id == 0)
        return 0;

    uint32_t leaving = 1u << (((player << 4) + (uint32_t)place) & 31u);
    if (Place_Leaving & leaving)
        return 0;

    uint32_t kind = (((uint32_t)place * 0x90u) & 0xffff0000u) | card->id;
    if ((uint16_t)CALL(Card_Type, kind) == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place))
        return 0;

    if ((card->flags4 & 0x10) && mode != 0) {
        uint32_t user = 1u - ((card->flags >> 14 & 1) ^ (card->flags & 1));
        if (player == user && place >= 5) {
            if ((uint16_t)CALL(Card_Type, target_id) == TYPE_TRAP) {
                if ((uint16_t)CALL(Card_Kind, target_id) != KIND_FAKE_TRAP)
                    return 0;
                if (!spot->used_up)
                    return 0;
            }
        }
    }
    return 1;
}
