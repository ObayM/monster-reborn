#include "../cards.h"

GAME_FN(0x597030, CDECLCALL, int, Ask_BrainCrusher, (Effect *effect)) {
    if (ASKED == 1) return ANSWER ? 1 : -1;
    if (ASKED) return 1;
    uint32_t player = OWNER(effect);
    effect->target_count = 0;
    int k = CALL(Player_FindMark, player, KIND_BRAIN_CRUSHER);
    if (k < 0) return -1;
    uint32_t which = GAME_VAR(uint8_t, ADDR(Player_MarkValue) + OWNER(effect) * SIDE + k * 2);
    uint32_t at = CALL(Card_FindLocation, which);
    uint32_t id = *(uint32_t *)CALL(Card_At, at & 0xff, at >> 8 & 0xff, at >> 16) & 0xfff;
    CALL(Effect_PushTarget, effect, which);
    CALL(Player_DropMark, OWNER(effect), KIND(EFFECT_ID(effect)), 0);
    if (COMPUTER(OWNER(effect))) ANSWER = 1;
    else {
        SHOW_NAME(0x100, 0xd, id);
        YES_OR_NO(1, 0);
    }
    ASK_STEP(ASKED + 1);
    return 0;
}
