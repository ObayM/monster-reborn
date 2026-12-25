#include "../decomp.h"

GAME_FN(0x56b5a0, CDECLCALL, uint32_t, Monster_CanChangePosition, (uint32_t player, uint32_t slot)) {
    uint32_t p = player & 1;
    uint32_t off = slot * 0x90 + p * 0xd44;
    uint32_t v;
    uint32_t r;
    int32_t n;

    if ((GAME_VAR(uint32_t, ADDR(Place_Card) + off) & 0xfff) == 0) {
        return 0;
    }
    if (GAME_VAR(uint32_t, ADDR(Place_State) + off) & 0x20000) {
        if (player != (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
            return 0;
        }
        CALL(Hint_Set, 3);
        return 0;
    }
    if (CALL(Player_HasMark, player, 0x3ca) != 0) goto fail;
    if (CALL(Place_CountAttached, player, slot, 0x15c) != 0) goto fail;
    if (CALL(Place_CountAttached, player, slot, 0x4dc) != 0) goto fail;

    r = CALL(Card_Kind, GAME_VAR(uint32_t, ADDR(Place_Card) + off) & 0xfff);
    n = (int32_t)CALL(Field_CountActiveBoth, 0x536) - (int32_t)((r & 0xffff) == 0x536);
    if (n > 0) goto fail;
    if (CALL(Place_HasMark, player, slot, 0x540) != 0) goto fail;
    if ((int32_t)CALL(Field_CountActiveBoth, 0x148) > 0 &&
        (GAME_VAR(uint8_t, ADDR(Place_Flags) + off) & 2) != 0 &&
        (CALL(Monster_Race, player, slot) & 0xffff) == 1) {
        goto fail;
    }

    v = GAME_VAR(uint32_t, ADDR(Place_Card) + off);
    if (CALL(Card_IsProhibited, v & 0xfff, ((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2) == 0) {
        return 1;
    }
    if (player != (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
        return 0;
    }
    CALL(Hint_Set, 0x10);
    return 0;

fail:
    if (player == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
        CALL(Hint_Set, 0x12);
    }
    return 0;
}
