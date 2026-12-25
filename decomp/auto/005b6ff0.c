#include "../types/duel.h"

/* Summons the hand card, paying tributes for high-level monsters. Returns 0 if a flip was done instead. */
GAME_FN(0x5b6ff0, CDECLCALL, uint32_t, Cpu_Summon, (uint32_t player, uint32_t hand_index, uint32_t set_only)) {
    /* the card's kind from the player's hand; 849 * 4 = sizeof(Player) */
    uint32_t kind = FIELD(uint16_t, (void *)ADDR(Player_Hand), (hand_index + (player & 1) * 849) * 4) & 0xfff;

    if (CALL(Player_CanNormalSummon, player) == 0)
        set_only = 1;

    uint32_t level = CALL(Card_Level, kind) & 0xffff;
    if (level == 0)
        return 1;

    if (level <= 4) {
        uint32_t zone = CALL(Field_FindFreeZone, player);
        CALL(Summon_FromHand, player, hand_index, zone, 0, (uint32_t)(set_only == 0));
        CALL(Player_ChangeFlag, player, PLAYER_FLAG_NORMAL_SUMMONED, 1);
        return 1;
    }

    if (level <= 6) {
        uint32_t tribute = CALL(Cpu_PickTributeFor, player, 0xffffffff, kind, 0);
        if (tribute == 0xffffffff)
            return 1;
        uint32_t tribute_player = tribute & 0xff;
        uint32_t tribute_zone = (tribute >> 8) & 0xff;
        uint32_t zone;

        if (tribute_player == player) {
            if (CALL(Cpu_WantsFlip, tribute_zone) != 0) {
                CALL(Summon_Flip, player, tribute_zone);
                return 0;
            }
            if (CALL(Zone_IsUsable, player, tribute_zone) != 0)
                zone = tribute_zone;
            else
                zone = CALL(Field_FindFreeZone, player);
        } else {
            zone = CALL(Field_FindFreeZone, player);
        }
        if ((int32_t)zone < 0)
            return 1;

        uint32_t tributes = (tribute_zone | (tribute_player << 4)) | 0x80;
        CALL(Summon_FromHand, player, hand_index, zone, tributes, (uint32_t)(set_only == 0));
        CALL(Player_ChangeFlag, player, PLAYER_FLAG_NORMAL_SUMMONED, 1);
        return 1;
    }

    /* level 7 or more: two tributes */
    uint32_t tribute1 = CALL(Cpu_PickTributeFor, player, 0xffffffff, kind, 0);
    uint32_t tribute2 = CALL(Cpu_PickTributeFor, player, tribute1, kind, 0);
    if (tribute1 == 0xffffffff || tribute2 == 0xffffffff)
        return 1;

    uint32_t t1_player = tribute1 & 0xff;
    uint32_t t1_zone = (tribute1 >> 8) & 0xff;
    uint32_t t2_player = tribute2 & 0xff;
    uint32_t t2_zone = (tribute2 >> 8) & 0xff;

    if (t1_player == player && CALL(Cpu_WantsFlip, t1_zone) != 0) {
        CALL(Summon_Flip, t1_player, t1_zone);
        return 0;
    }
    if (t2_player == player && CALL(Cpu_WantsFlip, t2_zone) != 0) {
        CALL(Summon_Flip, t2_player, t2_zone);
        return 0;
    }

    int found = 0;
    uint32_t zone = t1_player;
    if (t1_player == player) {
        zone = t1_zone;
        if (CALL(Zone_IsUsable, player, zone) != 0)
            found = 1;
    }
    if (!found) {
        if (t2_player == player) {
            zone = t2_zone;
            if (CALL(Zone_IsUsable, player, zone) != 0)
                found = 1;
        }
        if (!found)
            zone = CALL(Field_FindFreeZone, player);
    }
    if ((int32_t)zone < 0)
        return 1;

    uint32_t t2_byte = (uint8_t)(((uint8_t)(t2_player | 0xf8) << 4) | t2_zone);
    uint32_t t1_byte = (uint8_t)((uint8_t)(t1_player | 0xf8) << 4);
    uint32_t tributes = (t2_byte << 8) | t1_byte | t1_zone;

    CALL(Summon_FromHand, player, hand_index, zone, tributes, (uint32_t)(set_only == 0));
    CALL(Player_ChangeFlag, player, PLAYER_FLAG_NORMAL_SUMMONED, 1);
    return 1;
}
