#include "../cards.h"

/* the computer's choice, or the first monster it may take when it has none */
static uint32_t choose(uint8_t *card, uint32_t player, int32_t i)
{
    if (i < 0) for (i = 0; i < 5; i++) if (CALL(Effect_IsTarget, card, player ? 1 - OWNER(card) : OWNER(card), i)) break;
    return i;
}

GAME_FN(0x5963e0, CDECLCALL, uint32_t, Ask_MysticBox, (uint8_t *card, uint32_t link))
{
    switch (ASKED) {
    case 0: {
        FIELD(uint16_t, card, 4) &= 0x1fff;
        if (!CALL(CanUse_MysticBox, card, link, 0)) return 1;
        if (!COMPUTER(OWNER(card))) { SHOW(0x94); break; }
        uint32_t i = choose(card, 1, CALL(Cpu_PickTarget, card, 1 - OWNER(card), 1, 1, -1));
        CALL(Effect_AddTarget, card, 1 - OWNER(card), i);
        i = choose(card, 0, CALL(Cpu_PickTarget, card, OWNER(card), -1, -1, -1));
        CALL(Effect_AddTarget, card, OWNER(card), i);
        return 1;
    }
    case 2: SHOW(0x95); break;
    case 1: case 3: {
        if (CANCELLED) { ASK_STEP(ASKED - 1); return 0; }
        uint32_t places = ASKED == 1 ? 0xf00000 : 0xf0;
        CALL(Hint_WrongTarget);
        if (!CALL(Pick_ClickedOn, places)) return 0;
        uint32_t i = GAME_VAR(uint32_t, Cursor_Place) + GAME_VAR(uint32_t, Cursor_Index), player = GAME_VAR(uint32_t, Cursor_Player);
        if (!CALL(Effect_IsTarget, card, player, i) || !CALL(Ask_ConfirmTarget, card, player, i)) return 0;
        break;
    }
    default: return 1;
    }
    ASK_STEP(ASKED + 1);
    return 0;
}
