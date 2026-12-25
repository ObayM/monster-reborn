#include "../types/duel.h"

/* shows why the summon is not allowed, but only to the player on this screen */
static void Notify_5aae00(uint32_t player, uint32_t hint) {
    if (player == SEATS.viewer) CALL(Hint_Set, hint);
}

/* 0xc00 when the card can special summon itself from the hand */
GAME_FN(0x5aae00, CDECLCALL, uint32_t, Summon_CheckSpecial, (uint32_t player, uint32_t card)) {
    if ((uint16_t)card == 0) return 0;
    if (CALL(Card_IsMonster, card) == 0) return 0;
    if ((uint16_t)CALL(Card_Kind, card) != KIND_LA_JINN_THE_MYSTICAL_GENIE_OF_THE_LAMP &&
        CALL(Card_IsProhibited, card & 0xffff, 0xffffffff) != 0) {
        Notify_5aae00(player, 0x10);
        return 0;
    }
    if (CALL(Player_CanPayChainEnergy, player, card & 0xffff) == 0) {
        Notify_5aae00(player, 0x17);
        return 0;
    }
    if (CALL(Player_CanSpecialSummon, player) == 0) {
        Notify_5aae00(player, 0x11);
        return 0;
    }

    uint32_t kind = CALL(Card_Kind, card) & 0xffff;
    switch (kind) {
    case KIND_SCARY_MOTH:
    case KIND_GREAT_MOTH:
    case KIND_PERFECTLY_ULTIMATE_GREAT_MOTH:
        if (CALL(Summon_CheckGreatMoth, player, card & 0xffff) == 0) return 0;
        return 0xc00;

    case KIND_KNIGHT_OF_DESTINY:
        if (CALL(Summon_CheckKnightOfDestiny, player) == 0) return 0;
        return 0xc00;

    case KIND_LA_JINN_THE_MYSTICAL_GENIE_OF_THE_LAMP:
        if (CALL(Field_CountFreeZones, player) == 0) return 0;
        if (CALL(Field_CountActiveBoth, KIND_ANCIENT_LAMP) == 0) return 0;
        return 0xc00;

    case KIND_TOON_DARK_MAGICIAN_GIRL ... KIND_TOON_SUMMONED_SKULL:
    case KIND_BLUE_EYES_TOON_DRAGON: {
        if (CALL(Player_HasToonWorld, player) == 0) return 0;
        uint32_t level = CALL(Card_Level, card) & 0xffff;
        if (level <= 4) {
            if (CALL(Field_CountFreeZones, player) != 0) return 0xc00;
        } else {
            int32_t tributes = level <= 6 ? 1 : 2;
            if ((int32_t)CALL(Field_CountTributes, player, 0xffffffff) < tributes) {
                Notify_5aae00(player, 0);
                return 0;
            }
            if (CALL(Summon_HasRoom, player, 1) != 0) return 0xc00;
        }
        Notify_5aae00(player, 0xb);
        return 0;
    }

    case KIND_VALKYRION_THE_MAGNA_WARRIOR:
        if (CALL(Summon_CheckValkyrion, player) == 0) return 0;
        return 0xc00;

    case KIND_MASKED_BEAST_DES_GARDIUS:
        if (CALL(Summon_CheckDesGardius, player) == 0) return 0;
        return 0xc00;

    case KIND_THE_FIEND_MEGACYBER: {
        if (CALL(Field_CountFreeZones, player) == 0) return 0;
        int32_t opponent_monsters = (int32_t)CALL(Field_CountMonsters, 1 - player);
        int32_t own_monsters = (int32_t)CALL(Field_CountMonsters, player);
        if (own_monsters + 1 >= opponent_monsters) return 0;
        return 0xc00;
    }

    case KIND_DARK_NECROFEAR ... 0x5ef:
        if (CALL(Summon_CheckBanishing, player, card) == 0) return 0;
        return 0xc00;

    case KIND_GILASAURUS:
        if (CALL(Field_CountFreeZones, player) == 0) return 0;
        return 0xc00;

    default:
        return 0;
    }
}
