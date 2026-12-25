#include "../cards.h"

GAME_FN(0x597030, CDECLCALL, int, Ask_BrainCrusher, (uint8_t *card))
{
    if (ASKED == 1) return ANSWER ? 1 : -1;
    if (ASKED) return 1;
    uint32_t player = OWNER(card);
    FIELD(uint16_t, card, 4) &= 0x1fff;
    int k = CALL(Player_FindMark, player, 0x53c);
    if (k < 0) return -1;
    uint32_t which = GAME_VAR(uint8_t, ADDR(Player_MarkValue) + OWNER(card) * SIDE + k * 2), at = CALL(Card_FindLocation, which);
    uint32_t id = *(uint32_t *)CALL(Card_At, at & 0xff, at >> 8 & 0xff, at >> 16) & 0xfff;
    CALL(Effect_PushTarget, card, which);
    CALL(Player_DropMark, OWNER(card), KIND(EFFECT_ID(card)), 0);
    if (COMPUTER(OWNER(card))) ANSWER = 1;
    else { SHOW_NAME(0x100, 0xd, id); YES_OR_NO(1, 0); }
    ASK_STEP(ASKED + 1);
    return 0;
}
