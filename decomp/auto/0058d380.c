#include "../types/duel.h"

typedef struct CardRec CardRec;
struct CardRec {
    uint16_t id;       /* 0x00 */
    uint8_t pad02[2];  /* 0x02 */
    uint8_t flags;     /* 0x04 */
    uint8_t pad05[11]; /* 0x05 */
    uint16_t zone;     /* 0x10  bits 8..: side, bits 9..12: slot */
};
_Static_assert(offsetof(CardRec, id) == 0x00 &&
               offsetof(CardRec, flags) == 0x04 &&
               offsetof(CardRec, zone) == 0x10, "CardRec");

/* House of Adhesive Tape and Eatgaboon too */
GAME_FN(0x58d380, CDECLCALL, uint16_t, Run_TrapHole, (CardRec *card)) {
    uint16_t zone = card->zone;
    uint32_t player = (zone >> 8) & 1u;
    uint32_t slot = (zone >> 9) & 0xfu;

    if (card->flags & 4) {
        return 0;
    }

    uint32_t offset = 0x90u * slot + 0xd44u * player;
    uint32_t card_word = *(uint32_t *)(ADDR(Place_Card) + offset);
    if ((card_word & 0xfffu) == 0) {
        return card_word & 0xffff0000u;
    }
    if ((*(uint8_t *)(ADDR(Place_Flags) + offset) & 2) == 0) {
        return card_word & 0xffff0000u;
    }
    uint32_t serial = ((card_word >> 12) & 1u) + ((card_word >> 24) & 0x7fu) * 2u;
    if (serial != (uint32_t)(zone & 0xffu)) {
        return 0;
    }

    uint32_t kind = CALL(Card_Kind, (uint32_t)card->id) & 0xffffu;
    if (kind == KIND_HOUSE_OF_ADHESIVE_TAPE) {
        int32_t defense = (int32_t)CALL(Monster_Defense, player, slot);
        if (defense <= 500) {
            uint32_t result = CALL(Place_DestroyBy, card, player, slot);
            return result & 0xffff0000u;
        }
        return 0;
    }
    if (kind == KIND_EATGABOON) {
        int32_t attack = (int32_t)CALL(Monster_Attack, player, slot);
        if (attack <= 500) {
            uint32_t result = CALL(Place_DestroyBy, card, player, slot);
            return result & 0xffff0000u;
        }
        return 0;
    }
    if (kind == KIND_TRAP_HOLE) {
        int32_t attack = (int32_t)CALL(Monster_Attack, player, slot);
        if (attack >= 1000) {
            uint32_t result = CALL(Place_DestroyBy, card, player, slot);
            return result & 0xffff0000u;
        }
        return 0;
    }
    uint32_t result = CALL(Place_DestroyBy, card, player, slot);
    return result & 0xffff0000u;
}
