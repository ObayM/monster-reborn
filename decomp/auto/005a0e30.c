#include "../decomp.h"

/* Counts the defender's monsters the attacker can reach and remembers both fighters' serial numbers. */
GAME_FN(0x5a0e30, CDECLCALL, void, Battle_RememberTargets, (void)) {
    uint32_t count = 0;
    int32_t position = 0;
    do {
        uint32_t state = Battle_State & 0xffff;
        uint32_t can_fight = CALL(Monster_CanFight, state & 1, (state >> 8) & 7, (state >> 1) & 1, (uint32_t)position);
        if (can_fight != 0) count++;
        position++;
    } while (position <= 4);

    uint32_t monsters = CALL(Field_CountMonsters, (Battle_State >> 1) & 1);
    Battle_TargetCount = (uint16_t)(((count & 0xff) << 8) | (monsters & 0xff));

    position = 0;
    do {
        uint32_t state = Battle_State & 0xffff;
        uint32_t player, place;
        if (position == 0) {
            player = state & 1;
            place = state >> 8;
        } else {
            player = (state >> 1) & 1;
            place = state >> 0xb;
        }
        player &= 1;
        place &= 7;
        uint32_t card = GAME_VAR(uint32_t, ADDR(Place_Card) + (place * 0x24 + player * 0x351) * 4);
        uint32_t serial = ((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2;
        position++;
        GAME_VAR(uint16_t, ADDR(Battle_TargetCount) + position * 2) = (uint16_t)serial;
    } while (position < 2);
}
