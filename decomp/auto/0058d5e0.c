#include "../cards.h"

/* a card being played: which card it is, where it lies, and how far its effect has got */
typedef struct CardRec CardRec;
struct CardRec {
    uint16_t id;                /* 0x00 */
    union {
        uint16_t at;            /* 0x02  player in bit 0, place in bits 1 to 5 */
        struct {
            uint16_t player : 1;
            uint16_t place : 5;
            uint16_t index : 6;
        };
    };
    uint8_t flags;              /* 0x04 */
    uint8_t pad05[11];
    union {
        uint16_t zone;          /* 0x10 */
        struct {
            uint16_t serial : 8;    /* which copy of the card */
            uint16_t side : 1;      /* which player's table half */
            uint16_t slot : 4;
        };
    };
};
_Static_assert(offsetof(CardRec, flags) == 0x04 && offsetof(CardRec, zone) == 0x10, "CardRec");

GAME_FN(0x58d5e0, CDECLCALL, uint16_t, Run_WallOfIllusion, (CardRec *card)) {
    uint16_t fighter = GAME_VAR(uint16_t, ADDR(Battle_Fighters) + (Duel_Phase & 1) * 16);
    uint32_t player = fighter & 1;
    uint32_t slot = fighter >> 1 & 7;
    if (fighter & 0x10) return 0;
    if (Card_Serial(PLACE_OF(player, slot)->card.word) == fighter >> 8)
        CALL(Place_ReturnToHandBy, card, player, slot);
    return 0;
}
