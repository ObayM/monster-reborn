#include "../decomp.h"

static void Notify_5aae00(uint32_t p, uint32_t code) {
    if (p == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
        CALL(Hint_Set, code);
    }
}

/* 0xc00 when the card can special summon itself from the hand */
GAME_FN(0x5aae00, CDECLCALL, uint32_t, Summon_CheckSpecial, (uint32_t p1, uint32_t p2)) {
    uint32_t id;
    uint32_t v;

    if ((uint16_t)p2 == 0) return 0;
    if (CALL(Card_IsMonster, p2) == 0) return 0;
    if ((uint16_t)CALL(Card_Kind, p2) != 0x17a &&
        CALL(Card_IsProhibited, p2 & 0xffff, 0xffffffff) != 0) {
        Notify_5aae00(p1, 0x10);
        return 0;
    }
    if (CALL(Player_CanPayChainEnergy, p1, p2 & 0xffff) == 0) {
        Notify_5aae00(p1, 0x17);
        return 0;
    }
    if (CALL(Player_CanSpecialSummon, p1) == 0) {
        Notify_5aae00(p1, 0x11);
        return 0;
    }
    id = CALL(Card_Kind, p2) & 0xffff;

    if (id > 0x2fe) {
        if (id > 0x546) {
            if (id < 0x5ea) return 0;
            if (id > 0x5ef) {
                if (id != 0x5f0) return 0;
                if (CALL(Field_CountFreeZones, p1) == 0) return 0;
                return 0xc00;
            }
            if (CALL(Summon_CheckBanishing, p1, p2) == 0) return 0;
            return 0xc00;
        }
        if (id == 0x546) {
            int32_t a, b;
            if (CALL(Field_CountFreeZones, p1) == 0) return 0;
            a = (int32_t)CALL(Field_CountMonsters, 1 - p1);
            b = (int32_t)CALL(Field_CountMonsters, p1);
            if (b + 1 >= a) return 0;
            return 0xc00;
        }
        if (id == 0x34d) {
            if (CALL(Summon_CheckValkyrion, p1) == 0) return 0;
            return 0xc00;
        }
        if (id != 0x4e9) return 0;
        if (CALL(Summon_CheckDesGardius, p1) == 0) return 0;
        return 0xc00;
    }

    if (id != 0x2fe) {
        if (id == 0x175) {
            if (CALL(Summon_CheckKnightOfDestiny, p1) == 0) return 0;
            return 0xc00;
        }
        if (id < 0x175) {
            if (id < 0x37) return 0;
            if (id > 0x38 && id != 0x42) return 0;
            if (CALL(Summon_CheckGreatMoth, p1, p2 & 0xffff) == 0) return 0;
            return 0xc00;
        }
        if (id == 0x17a) {
            if (CALL(Field_CountFreeZones, p1) == 0) return 0;
            if (CALL(Field_CountActiveBoth, 0x4db) == 0) return 0;
            return 0xc00;
        }
        if (id < 0x2d6) return 0;
        if (id > 0x2d8) return 0;
    }

    if (CALL(Player_HasToonWorld, p1) == 0) return 0;
    v = CALL(Card_Level, p2) & 0xffff;

    if (v <= 4) {
        if (CALL(Field_CountFreeZones, p1) != 0) return 0xc00;
    } else if (v <= 6) {
        if ((int32_t)CALL(Field_CountTributes, p1, 0xffffffff) < 1) {
            Notify_5aae00(p1, 0);
            return 0;
        }
        if (CALL(Summon_HasRoom, p1, 1) != 0) return 0xc00;
    } else {
        if ((int32_t)CALL(Field_CountTributes, p1, 0xffffffff) < 2) {
            Notify_5aae00(p1, 0);
            return 0;
        }
        if (CALL(Summon_HasRoom, p1, 1) != 0) return 0xc00;
    }
    Notify_5aae00(p1, 0xb);
    return 0;
}
