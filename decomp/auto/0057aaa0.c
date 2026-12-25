#include "../types/duel.h"

/* Warrior Elimination, Eternal Rest and the others against one type */
GAME_FN(0x57aaa0, CDECLCALL, uint32_t, Target_KindToDestroy, (const Effect *effect, uint32_t spot)) {
    uint16_t card = *(const uint16_t *)effect;
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t race = CALL(Monster_Race, player, place);
    /* original spills the call result over its dead first-argument stack slot */
    *(uint32_t *)((uint8_t *)guest_frame() + 0x14) = race;
    uint16_t monster_race = (uint16_t)race;

    if (place < 5) {
        uint32_t off = place * 0x90 + (player & 1) * 0xd44;
        if ((*(uint32_t *)((uint8_t *)ADDR(Place_Card) + off) & 0xfff) != 0
            && CALL(Monster_IgnoresSpells, player, place) == 0
            && (*(uint8_t *)((uint8_t *)ADDR(Place_Flags) + off) & 2) != 0) {
            uint32_t id = CALL(Card_Kind, (uint32_t)card) & 0xffff;
            if (id > 0x296) {
                if (id == 0x297) return monster_race == 8;
                if (id == 0x40c) return monster_race == KIND_RIGHT_ARM_OF_THE_FORBIDDEN_ONE;
                if (id == 0x40d) return monster_race == 3;
                return 0;
            }
            if (id == 0x296) return monster_race == 6;
            switch (id) {
            case 0x28c: return monster_race == KIND_TIME_WIZARD;
            case 0x28f: return (int32_t)CALL(Monster_CountEquips, player, place) > 0;
            case 0x293: return monster_race == 7;
            case 0x295: return monster_race == 10;
            default: return 0;
            }
        }
    }
    return 0;
}
