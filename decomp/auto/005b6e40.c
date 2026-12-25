#include "../types/duel.h"

/* whether the computer would turn this set monster face up for its flip effect */
GAME_FN(0x5b6e40, CDECLCALL, uint32_t, Cpu_WantsFlip, (uint32_t place))
{
    uint32_t player = Duel_Phase & 1;
    if (CALL(Monster_CanChangePosition, player, place) == 0)
        return 0;

    player = Duel_Phase & 1;
    if (CALL(Player_CanNormalSummon, player) == 0)
        return 0;

    player = Duel_Phase & 1;
    uint32_t offset = place * 0x90u + player * 0xd44u;
    uint8_t *table = (uint8_t *)ADDR(Place_Card);
    uint32_t card = *(uint32_t *)(table + offset) & 0xfffu;
    if (*(uint8_t *)(table + offset + 6) & 2)
        return 0;

    if (CALL(Card_HasFlipEffect, card, 0) == 0)
        return 0;

    uint32_t kind = CALL(Card_Kind, card) & 0xffffu;

    if (kind == KIND_MORPHING_JAR) {
        player = Duel_Phase & 1;
        if (*(uint8_t *)(ADDR(Player_HandCount) + player * 0xd44u) <= 5)
            return 1;
        return 0;
    }

    if (kind > KIND_MORPHING_JAR) {
        if (kind > KIND_CYBER_JAR) {
            if (kind != KIND_MORPHING_JAR_2)
                return 1;
            goto field_compare;
        }
        if (kind == KIND_CYBER_JAR)
            goto field_compare;
        if (kind != KIND_PENGUIN_SOLDIER && kind != KIND_MUTANT_MINDMASTER)
            return 1;
        goto count_monsters;
    }

    if (kind > KIND_OLD_VINDICTIVE_MAGICIAN) {
        if (kind == KIND_EVILSWARM_HRAESVELG)
            goto count_monsters;
        if (kind != KIND_TIGER_DRAGON)
            return 1;
        player = (~Duel_Phase) & 1;
        if ((int32_t)CALL(Field_CountSpells, player, 0, 0, 1) >= 2)
            return 1;
        return 0;
    }

    if (kind == KIND_OLD_VINDICTIVE_MAGICIAN)
        goto count_monsters;

    if (kind != KIND_TOY_MAGICIAN && kind != KIND_TRAP_MASTER)
        return 1;

    player = (~Duel_Phase) & 1;
    uint32_t ready = CALL(Field_CountSetReady, player, 0);
    player = (~Duel_Phase) & 1;
    uint32_t face_up = CALL(Field_CountFaceUpSpells, player);
    if (ready + face_up != 0)
        return 1;
    return 0;

count_monsters:
    player = (~Duel_Phase) & 1;
    if (CALL(Field_CountMonsters, player) != 0)
        return 1;
    return 0;

field_compare:
    player = Duel_Phase & 1;
    if ((int32_t)CALL(Cpu_CompareFields, player) >= 0)
        return 0;
    return 1;
}
