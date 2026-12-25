#include "../types/duel.h"

/* Chooses a monster from the hand to summon, -1 when none is worth it */
GAME_FN(0x5b16c0, CDECLCALL, int32_t, Cpu_PickSummon, (uint32_t player)) {
    uint32_t me = player;
    int32_t found;
    int32_t has_tribute = ((int32_t)CALL(Cpu_PickCheapTribute, me, 0xffffffff, 1) != -1);
    uint32_t side, hand_offset, count, i;
    int32_t max_attack, best, best_index;
    uint32_t opponent, place;
    uint32_t hand_card;

    if (!has_tribute && CALL(Field_CountFreeZones, me) != 0) {
        opponent = 1 - me;
        if ((int32_t)CALL(Field_CountMonsters, opponent) > 0) {
            found = (int32_t)CALL(Hand_FindKind, me, KIND_OLD_VINDICTIVE_MAGICIAN);
            if (found > -1) return found;
            found = (int32_t)CALL(Hand_FindKind, me, KIND_EVILSWARM_HRAESVELG);
            if (found > -1) return found;
        }
        if ((int32_t)CALL(Grave_CountType, me, TYPE_SPELL) > 0) {
            found = (int32_t)CALL(Hand_FindKind, me, KIND_MAGICIAN_OF_FAITH);
            if (found > -1) return found;
        }
        if ((int32_t)CALL(Grave_CountType, me, TYPE_TRAP) > 0) {
            found = (int32_t)CALL(Hand_FindKind, me, KIND_MASK_OF_DARKNESS);
            if (found > -1) return found;
        }
        {
            uint32_t own_side = me & 1;
            uint32_t own_count = GAME_VAR(uint8_t, ADDR(Player_HandCount) + own_side * 0xd44);
            uint32_t other_side = (0xffffffff - me) & 1;
            uint32_t other_count = GAME_VAR(uint8_t, ADDR(Player_HandCount) + other_side * 0xd44);
            if (own_count < 3 || (int32_t)other_count > (int32_t)(own_count + 2)) {
                found = (int32_t)CALL(Hand_FindKind, me, KIND_SKELENGEL);
                if (found > -1) return found;
                found = (int32_t)CALL(Hand_FindKind, me, KIND_MORPHING_JAR);
                if (found > -1) return found;
            }
        }
        if ((int32_t)CALL(Field_CountActive, opponent, KIND_SWORDS_OF_REVEALING_LIGHT) > 0) {
            found = (int32_t)CALL(Hand_FindKind, me, KIND_WEATHER_REPORT);
            if (found > -1) return found;
        }
        if ((int32_t)CALL(Field_CountActive, opponent, KIND_DRAGON_CAPTURE_JAR) > 0) {
            found = (int32_t)CALL(Hand_FindKind, me, KIND_DRAGON_PIPER);
            if (found > -1) return found;
        }
        if ((int32_t)CALL(Field_CountSpells, opponent, 0, 0, 1) > 1) {
            found = (int32_t)CALL(Hand_FindKind, me, KIND_BOWGANIAN);
            if (found > -1) return found;
        }
        if ((int32_t)CALL(Field_CountSetReady, opponent, 0) > 1) {
            found = (int32_t)CALL(Hand_FindKind, me, KIND_TIGER_DRAGON);
            if (found > -1) return found;
        }
        if ((int32_t)CALL(Field_CountSetReady, opponent, 0) > 0) {
            found = (int32_t)CALL(Hand_FindKind, me, KIND_TRAP_MASTER);
            if (found > -1) return found;
        }
        if ((int32_t)CALL(Cpu_CompareFields, me) < 0) {
            found = (int32_t)CALL(Hand_FindKind, me, KIND_MORPHING_JAR_2);
            if (found > -1) return found;
            found = (int32_t)CALL(Hand_FindKind, me, KIND_CYBER_JAR);
            if (found > -1) return found;
        }
    }

    max_attack = 0;
    for (place = 0; (int32_t)place < 5; place++) {
        int32_t attack = (int32_t)CALL(Monster_Attack, 1 - me, place);
        if (max_attack < attack) max_attack = attack;
    }
    best = (int32_t)CALL(Cpu_GetBestStat, me, me, 0xffffffff, 1, 0);
    side = me & 1;
    hand_offset = side * 0xd44;
    best_index = -1;
    count = GAME_VAR(uint8_t, ADDR(Player_HandCount) + hand_offset);
    if (count != 0) {
        hand_card = ADDR(Player_Hand) + hand_offset;
        i = 0;
        do {
            uint32_t card_id = GAME_VAR(uint16_t, hand_card) & 0xfff;
            uint16_t defense = (uint16_t)CALL(Card_Defense, card_id);
            uint16_t attack = (uint16_t)CALL(Card_Attack, card_id);
            uint16_t stronger;
            int32_t stat;
            if (attack > defense) stronger = (uint16_t)CALL(Card_Attack, card_id);
            else stronger = (uint16_t)CALL(Card_Defense, card_id);
            stat = (int32_t)(uint32_t)stronger;
            if (CALL(Summon_CheckNormal, me, card_id) != 0) {
                uint32_t kind = CALL(Card_Kind, card_id);
                if (CALL(Cpu_ShouldKeep, me, 2, kind) == 0) {
                    int worth_it = 0;
                    if ((best < stat && max_attack <= stat) ||
                        (has_tribute && (uint16_t)CALL(Card_Level, card_id) > 4)) {
                        if ((uint16_t)CALL(Card_Level, card_id) > 4 ||
                            CALL(Field_CountFreeZones, me) != 0) {
                            if (CALL(Cpu_HasTributesFor, me, card_id, 0) != 0) worth_it = 1;
                        }
                    }
                    if (worth_it) {
                        best_index = (int32_t)i;
                        best = stat;
                    }
                }
            }
            i++;
            hand_card += 4;
        } while ((int32_t)i < (int32_t)GAME_VAR(uint8_t, ADDR(Player_HandCount) + hand_offset));
        if (best_index > -1) return best_index;
    }

    if (CALL(Field_CountFreeZones, me) != 0) {
        uint32_t losing = CALL(Cpu_WouldLoseNextTurn, me);
        uint32_t keep_level = (losing != 0) ? 1 : 2;
        count = GAME_VAR(uint8_t, ADDR(Player_HandCount) + hand_offset);
        if (count != 0) {
            hand_card = ADDR(Player_Hand) + hand_offset;
            i = 0;
            do {
                uint32_t card_id = GAME_VAR(uint16_t, hand_card) & 0xfff;
                if ((uint16_t)CALL(Card_Level, card_id) <= 4 &&
                    CALL(Summon_CheckNormal, me, card_id) != 0) {
                    uint32_t kind = CALL(Card_Kind, card_id);
                    if (CALL(Cpu_ShouldKeep, me, keep_level, kind) == 0) return (int32_t)i;
                }
                hand_card += 4;
                i++;
            } while ((int32_t)i < (int32_t)GAME_VAR(uint8_t, ADDR(Player_HandCount) + hand_offset));
        }
    }
    return -1;
}
