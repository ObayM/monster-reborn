#include "../types/duel.h"

/* 1 defense, 0 attack, -1 doesn't matter */
GAME_FN(0x5adec0, CDECLCALL, uint32_t, Cpu_PickPosition, (uint32_t player, uint32_t place)) {
    uint32_t side = player & 1;
    Place *spot = PLACE_OF(player, place);
    uint32_t id = spot->card.id;
    uint16_t *flags = &spot->flags;
    uint32_t stats[3];
    uint32_t kind = CALL(Card_Kind, id) & 0xffff;

    if (kind <= KIND_ANCIENT_LAMP) {
        if (kind == KIND_ANCIENT_LAMP || kind == KIND_BLAST_SPHERE || kind == KIND_KISEITAI) {
            if ((*(uint8_t *)flags & 2) == 0)
                return 1;
        }
    } else if (kind == KIND_DANCING_FAIRY) {
        if (*(uint8_t *)flags & 2) {
            if (CALL(Field_CountMonsters, 1 - player) == 0) {
                if ((int32_t)CALL(Field_CountMonsters, player) > 1)
                    return 1;
            }
        }
    } else if (kind == KIND_VANITYS_FIEND) {
        if ((*(uint8_t *)flags & 2) == 0) {
            uint32_t theirs_only = 0;
            uint32_t other = ((uint32_t)-1 - player) & 1;
            for (int i = 0; i < 5; i++) {
                Place *theirs = &PLAYERS[other].places[i];
                if (theirs->card.id != 0 && theirs->special_summoned) theirs_only = 1;
            }
            if (theirs_only) {
                for (int i = 0; i < 5; i++) {
                    Place *mine = &PLAYERS[side].places[i];
                    if (mine->card.id != 0 && mine->special_summoned) theirs_only = 0;
                }
                if (theirs_only)
                    return 0;
            }
        }
    }
    if (CALL(Card_HasFlipEffect, id, 0xffffffff) != 0 && (*(uint8_t *)flags & 2) == 0)
        return 1;

    /* a face-down monster is turned up for a moment to work out its stats */
    uint16_t before = *flags;
    if (before & 2) {
        CALL(Monster_CalcStats, player, place, stats);
    } else {
        *flags = before | 2;
        CALL(Monster_CalcStats, player, place, stats);
        *flags &= 0xfffd;
    }
    return CALL(Cpu_JudgePosition, player, stats[1], stats[2]);
}
