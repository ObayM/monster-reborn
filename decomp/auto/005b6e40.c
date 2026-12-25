#include "../decomp.h"

GAME_FN(0x5b6e40, CDECLCALL, uint32_t, Cpu_WantsFlip, (uint32_t slot))
{
    uint32_t side;
    uint32_t idx;
    uint32_t card;
    uint32_t id;
    uint32_t r1, r2;
    uint8_t *base;

    side = (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) & 1);
    if (CALL(Monster_CanChangePosition, side, slot) == 0)
        return 0;

    side = (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) & 1);
    if (CALL(Player_CanNormalSummon, side) == 0)
        return 0;

    side = (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) & 1);
    idx = slot * 0x90u + side * 0xd44u;
    base = (uint8_t *)Place_Card;
    card = *(uint32_t *)(base + idx) & 0xfffu;
    if (*(uint8_t *)(base + idx + 6) & 2)
        return 0;

    if (CALL(Card_HasFlipEffect, card, 0) == 0)
        return 0;

    id = CALL(Card_Kind, card) & 0xffffu;

    if (id == 0x24eu) {
        side = (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) & 1);
        if (*(uint8_t *)(Player_HandCount + side * 0xd44u) <= 5)
            return 1;
        return 0;
    }

    if (id > 0x24eu) {
        if (id > 0x452u) {
            if (id != 0x48bu)
                return 1;
            goto L_neg_check;
        }
        if (id == 0x452u)
            goto L_neg_check;
        if (id != 0x259u && id != 0x280u)
            return 1;
        goto L_count_active;
    }

    if (id > 0x1f4u) {
        if (id == 0x21cu)
            goto L_count_active;
        if (id != 0x249u)
            return 1;
        side = (uint32_t)((~GAME_VAR(uint8_t, Duel_Phase)) & 1);
        r1 = CALL(Field_CountSpells, side, 0, 0, 1);
        if ((int32_t)r1 >= 2)
            return 1;
        return 0;
    }

    if (id == 0x1f4u)
        goto L_count_active;

    if (id != 0x53u && id != 0xdfu)
        return 1;

    side = (uint32_t)((~GAME_VAR(uint8_t, Duel_Phase)) & 1);
    r1 = CALL(Field_CountSetReady, side, 0);
    side = (uint32_t)((~GAME_VAR(uint8_t, Duel_Phase)) & 1);
    r2 = CALL(Field_CountFaceUpSpells, side);
    if (r1 + r2 != 0)
        return 1;
    return 0;

L_count_active:
    side = (uint32_t)((~GAME_VAR(uint8_t, Duel_Phase)) & 1);
    r1 = CALL(Field_CountMonsters, side);
    if (r1 != 0)
        return 1;
    return 0;

L_neg_check:
    side = (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) & 1);
    r1 = CALL(Cpu_CompareFields, side);
    if ((int32_t)r1 >= 0)
        return 0;
    return 1;
}
