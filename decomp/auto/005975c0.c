#include "../decomp.h"

/* what the menu offers on a card while the game waits for an answer */
GAME_FN(0x5975c0, CDECLCALL, uint16_t, Chain_CardActions,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    switch (p3) {
    case 0:
    case 5:
        if (CALL(Effect_CanUseAt, p1, GAME_VAR(uint32_t, Duel_Seats) & 1u, p2, p3 + p4) != 0)
            return 8;
        return 0;

    case 0xb: {
        uint32_t elem = p4 + (p2 & 1u) * 0x351u;
        volatile uint16_t *rec = (volatile uint16_t *)(Player_Hand + elem * 4u);

        if ((int32_t)CALL(Card_SpellSpeed, (uint32_t)*rec & 0xfffu) <= 0)
            return 0;
        CALL(Hint_Set, 4u);
        if ((int32_t)CALL(Card_SpellSpeed, (uint32_t)*rec & 0xfffu) <= 1)
            return 0;
        if (CALL(Effect_CanUseInHand, p1, p2, p4) != 0)
            return 8;
        return 0;
    }

    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf: {
        uint32_t a = CALL(Menu_CanViewPile, p2, p3);
        uint32_t b = CALL(Menu_CanUsePile, p1,
                                GAME_VAR(uint32_t, Cursor_Player),
                                GAME_VAR(uint32_t, Cursor_Place));
        return ((a & 0xffffu) | (b & 0xffffu)) & 0xffffu;
    }

    default:
        return 0;
    }
}
