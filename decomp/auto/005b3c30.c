#include "../types/duel.h"

/* what Effect_CanUseAt looks at: one spell and trap card of the table, as an Effect */
typedef struct CardProbe {
    uint16_t id;          /* 0x00 */
    uint8_t player;       /* 0x02  who the card belongs to */
    uint8_t pad;          /* 0x03  the rest of Effect.from, empty */
    uint16_t serial;      /* 0x04  the card's serial number where Effect.flags keeps it */
    uint16_t target0;     /* 0x06  Effect.targets, all empty */
    uint16_t target1;     /* 0x08 */
    uint16_t target2;     /* 0x0a */
    uint16_t target3;     /* 0x0c */
    uint16_t target4;     /* 0x0e */
    uint16_t value_low;   /* 0x10  Effect.value, empty */
    uint16_t value_high;  /* 0x12 */
} CardProbe;
_Static_assert(offsetof(CardProbe, serial) == 0x04 && offsetof(CardProbe, target0) == 0x06 &&
               offsetof(CardProbe, value_high) == 0x12 && sizeof(CardProbe) == 0x14, "CardProbe");

/* is there a card of this kind among the set spells and traps whose effect could be used now? */
GAME_FN(0x5b3c30, CDECLCALL, uint32_t, Cpu_HasUsable, (uint32_t player, uint32_t kind)) {
    Place *place = &PLAYER_OF(player)->places[PLACE_SPELL];
    for (int spot = PLACE_SPELL; spot < 10; spot++, place++) {
        uint32_t word = place->card.word;
        if ((word & 0xfff) == 0) {
            continue;
        }
        CardProbe probe;
        probe.target0 = 0;
        probe.target1 = 0;
        probe.target2 = 0;
        probe.target3 = 0;
        probe.target4 = 0;
        probe.value_low = 0;
        probe.value_high = 0;
        probe.id = word & 0xfff;
        probe.pad = 0;
        probe.serial = (Card_Serial(word) << 5) & 0x1fe0;
        probe.player = player & 1;
        if ((uint16_t)CALL(Card_Kind, probe.id) == (uint16_t)kind) {
            if (CALL(Effect_CanUseAt, &probe, player, player, spot) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
