#include "../types/duel.h"

/* what may be done with a card in hand: 1 summon it, 0x10 set it */
GAME_FN(0x5aab90, CDECLCALL, uint32_t, Summon_CheckNormal, (uint32_t player, uint32_t card)) {
    uint32_t may_summon = 1;
    uint32_t may_set = 0x10;
    uint32_t may_summon_itself = 0;

    if ((uint16_t)card == 0) return 0;
    if (CALL(Card_IsMonster, card) == 0) return 0;
    uint32_t kind = card & 0xffff;
    if (CALL(Card_IsProhibited, kind, 0xffffffff) != 0) {
        if (player == SEATS.viewer) CALL(Hint_Set, 0x10);
        return 0;
    }
    if (CALL(Player_CanPayChainEnergy, player, kind) == 0) {
        if (player == SEATS.viewer) CALL(Hint_Set, 0x17);
        return 0;
    }
    if (CALL(Card_IsSpecialSummonOnly, card) != 0) return 0;
    if (CALL(Player_CanNormalSummon, player) == 0) {
        /* Light of Intervention still allows setting */
        if (CALL(Field_CountActiveBoth, KIND_LIGHT_OF_INTERVENTION) != 0) may_set = 0;
        may_summon = 0;
        if (player == SEATS.viewer) CALL(Hint_Set, 0x11);
    }
    /* Swift Gaia: may be summoned without a tribute as the only card in hand */
    if ((uint16_t)CALL(Card_Kind, card) == KIND_SWIFT_GAIA_THE_FIERCE_KNIGHT) {
        if (PLAYER_OF(player)->hand_count == 1) {
            if (CALL(Field_CountFreeZones, player) != 0) may_summon_itself = may_summon;
        }
    }
    uint32_t level = CALL(Card_Level, card) & 0xffff;
    if (level <= 4) {
        if (CALL(Field_CountFreeZones, player) == 0) {
            if (player == SEATS.viewer) CALL(Hint_Set, 0xb);
            return may_summon_itself;
        }
    } else {
        int32_t tributes = (int32_t)CALL(Field_CountTributesForSummon, player, 0xffffffff);
        int32_t needed = (level <= 6) ? 1 : 2;
        if (tributes < needed) {
            if (player == SEATS.viewer) CALL(Hint_Set, 0);
            return may_summon_itself;
        }
        if (CALL(Summon_HasRoom, player, 0) == 0) {
            if (player == SEATS.viewer) CALL(Hint_Set, 0xb);
            return may_summon_itself;
        }
    }
    return may_summon_itself | (may_set | may_summon);
}
