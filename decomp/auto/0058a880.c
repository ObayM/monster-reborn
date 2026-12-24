#include "../cards.h"

/* card 0x1da's kind of effect: both players draw a card, see it, and may use it at once */
#define SIDE_BIT(side) ((side) ? 0x8000 : 0)
#define WAIT GAME_VAR(uint16_t, 0xa55c8c)
#define ASKING GAME_VAR(uint16_t, 0xa55c8a)    /* the step, and the player in the upper half */
GAME_FN(0x58a880, CDECLCALL, uint16_t, Effect_58a880, (uint8_t *effect))
{
    if (effect[4] & 4) return 0;
    uint32_t side = ASKING >> 8, id, owner;
    switch (ASKING & 0xff) {
    case 0x80:
        CALL_CDECL(0x576940, effect, 0x1f001f);
        if ((EFFECT_AT(effect) & 0xfc0) == 0x500) {
            CALL_CDECL(0x578030, effect, 0);
            CALL_CDECL(0x578030, effect, 1);
        }
        return 0x7f;
    case 0x7f:
        side = TURN_OF;
        uint16_t wait = (WAIT & 0xff00) | 5;
        ASKING = side << 8 | (ASKING & 0xff);
        WAIT = wait;
        FIELD(uint16_t, effect, 8) = 0;
        FIELD(uint16_t, effect, 6) = 0;
        FIELD(uint16_t, effect, 10) = CALL_CDECL(0x570b40, 0);
        FIELD(uint16_t, effect, 12) = CALL_CDECL(0x570b40, 1, 0);
        CALL_CDECL(0x5b9170, SIDE_BIT(ASKING & 0xff00) | 0xf1, 0x1e, 0, 0, 1, 0);
        CALL_CDECL(0x579810);
        return 0x7e;
    case 0x7e: {
        if (!(COUNT(side, 4) & 0xff00)) return 0x7a;
        uint32_t *card = (uint32_t *)(0xa56574 + (side & 1) * SIDE);
        id = *card & 0xfff, owner = *card >> 12 & 1;
        CALL_CDECL(0x578430, side, id);
        if (!CALL_CDECL(0x570be0, side, card, side, id)) {
            uint32_t kind = CALL_CDECL(0x4022e0, id, 0xd, 0);
            CALL_CDECL(0x5b9170, SIDE_BIT(side) | 0x20, kind, 0xd, 0);
        }
        CALL_CDECL(0x5b9170, SIDE_BIT(side) | 0xf1, 0x1e, 0, 0);
        if (!CALL_CDECL(0x402690, id, SIDE_BIT(side) | 0xf1, 0x1e, 0, 0) || (uint16_t)CALL_CDECL(0x4026c0, id) >= 5 || CALL_CDECL(0x567a00, id)) return 0x7c;
        if ((int)CALL_CDECL(0x56a000, owner) > 0 && FIELD(uint16_t, effect, 10 + owner * 2)) {
            CALL_CDECL(0x5675c0, 0xa55c90, card);
            return 0x7d;
        }
        CALL_CDECL(0x578bb0, side, 1, 0);
        return 0x7a;
    }
    case 0x7d:
        owner = GAME_VAR(uint32_t, 0xa55c90) >> 12 & 1;
        CALL_CDECL(0x5adb10, owner, 0xa55c90, 0, 0, 0xd, side);
        FIELD(uint16_t, effect, 6 + owner * 2) |= 1 << (CALL_CDECL(0x56a030, owner, owner, 0xa55c90, 0, 0, 0xd, side) & 31);
        return 0x7a;
    case 0x7c:
        CALL_CDECL(0x5b9170, SIDE_BIT(side) | 0x61, 1, 1, 0);
        return 0x7a;
    case 0x7a:
        WAIT = (WAIT & 0xff00) | ((WAIT - 1) & 0xff);
        if (WAIT & 0xff) return 0x7e;
        WAIT = (WAIT & 0xff00) | 5;
        ASKING = ((1 - side) & 0xff) << 8 | (ASKING & 0xff);
        return (uint8_t)(ASKING >> 8) != TURN_OF ? 0x7e : 0x78;
    case 0x78:
        for (int i = 0; i < 2; i++) { side = TURN_OF ^ i; CALL_CDECL(0x576170, side, FIELD(uint16_t, effect, 6 + side * 2)); }
        for (int i = 0; i < 2; i++) CALL_CDECL(0x5797e0, TURN_OF ^ i);
        CALL_CDECL(0x579890);
    }
    return 0;
}
