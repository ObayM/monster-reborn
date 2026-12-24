#include "../cards.h"

/* asks for the target of a card's effect: a message, yes or no, picking it on the table, and then the effect on it. 1 when it's over */
#define TARGET_STEP GAME_VAR(uint16_t, 0xa55cea)   /* 0x80: with a card */
#define TARGET_CARD ((uint8_t *)0xa55d14)          /* like the cards whose effect is running */
#define MENU GAME_VAR(uint16_t, 0xa57804)
#define WHERE GAME_VAR(uint16_t, 0xa5780a)
#define INDEX GAME_VAR(uint8_t, 0xa5780c)
#define STEP_BY(n) (TARGET_STEP = (TARGET_STEP & ~0x7f) | ((TARGET_STEP + (n)) & 0x7f))
GAME_FN(0x5986a0, CDECLCALL, uint32_t, PickTarget_5986a0, (void))
{
    char line[0x100];
    uint32_t with = TARGET_STEP & 0x80, x, y, extra, player, place;
    uint16_t *card = with ? (uint16_t *)0xa55d28 : 0, id;
    switch (TARGET_STEP & 0x7f) {
    case 0:
        if (with) {
            uint32_t text = TYPE(*card) < 0x15 ? 7 : 8;
            id = *card;
            CALL_CDECL(0x5bdf40, line, text, CALL_CDECL(0x402290, id), id);
        } else CALL_CDECL(0x597b50, line);
        SHOW(line);
        CALL_CDECL(0x5bf9a0, 1, 0, line);
        break;
    case 1:
        if (!ANSWER) { CALL_CDECL(0x5bd050, 0xf055, 0, 0, 0); return 1; }
        MENU &= ~3;
        break;
    case 2:
        if (!CALL_CDECL(0x5beed0) || GAME_VAR(uint8_t, 0xa54e54) & 2) {
            MENU &= ~1;
            GAME_VAR(uint16_t, 0xa57808) &= 0xff00;
            CALL_CDECL(0x5bf4b0);
            if (CANCELLED) TARGET_STEP &= 0xff80;
            return 0;
        }
        if (!CALL_CDECL(0x5b88d0) && MENU & 1) CALL_CDECL(0x5b8910);
        else {
            x = GAME_VAR(uint32_t, 0xa55044), y = GAME_VAR(uint32_t, 0xa55048), extra = GAME_VAR(uint32_t, 0xa5504c);
            uint16_t clicked = CALL_CDECL(0x5beeb0);
            if (y >= 12 && y <= 15 || (!y || y == 5 || y == 10 || y == 11) && clicked && (uint16_t)CALL_CDECL(0x5beeb0)) {
                GAME_VAR(uint16_t, 0xa57808) &= 0xff00;
                uint16_t can = TARGET_STEP & 0x80 ? CALL_CDECL(0x5baa00, card, x, y, extra) : CALL_CDECL(0x5975c0, TARGET_CARD, x, y, extra);
                GAME_VAR(uint16_t, 0xa57806) = can;
                MENU = (MENU & ~1) | (can != 0);
            }
            CALL_CDECL(0x5b88a0);
            if (MENU & 1) CALL_CDECL(0x5b8910);
            else { GAME_VAR(uint16_t, 0xa57808) &= 0xff00; CALL_CDECL(0x5bf4b0); }
        }
        if (!(MENU & 2)) return 0;
        break;
    case 3:
        if ((MENU & 0x78) == 0x60) {
            player = WHERE >> 8 & 1, place = WHERE >> 9;
            CALL_CDECL(0x41cea0, player, place);
            CALL_CDECL(0x40c940, WHERE >> 8 & 1, (WHERE >> 9) - 11, -1, WHERE >> 9, player, place);
            MENU &= ~2;
            STEP_BY(-1);
            return 0;
        }
        MENU &= ~2;
        if (with) CALL_CDECL(0x5b9170, (WHERE & 0xff00) << 7 | 7, 0, 0, 0);
        CALL_CDECL(0x5bddf0, TARGET_CARD, 0x14);
        EFFECT_AT(TARGET_CARD) = (EFFECT_AT(TARGET_CARD) & ~0x3f) | (WHERE >> 8 & 1) | (((WHERE >> 9) + INDEX) & 0x1f) << 1;
        uint8_t *at = PLACE(EFFECT_AT(TARGET_CARD), EFFECT_AT(TARGET_CARD) >> 1 & 0x1f);
        EFFECT_ID(TARGET_CARD) = ID(at);
        EFFECT_AT(TARGET_CARD) = (EFFECT_AT(TARGET_CARD) & ~0x3000) | 0x1000;
        FIELD(uint16_t, TARGET_CARD, 4) = (FIELD(uint16_t, TARGET_CARD, 4) & ~0x1fe0) | SERIAL(CARD(at)) << 5;
        place = INDEX + (WHERE >> 9);
        if (!(PLACE(WHERE >> 8, place)[6] & 2)) {
            EFFECT_AT(TARGET_CARD) &= ~0x3000;
            CALL_CDECL(0x5b9170, (WHERE & 0xff01) << 7 | 0x91, place, 0, 0);
        }
        break;
    case 4: CALL_CDECL(0x5ba880, TARGET_CARD, card, 0);
    default: return 1;
    }
    STEP_BY(1);
    return 0;
}
