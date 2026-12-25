#include "../decomp.h"

/* whether the monster in place is strengthened by one of the other player's face up cards */

GAME_FN(0x56f5c0, CDECLCALL, uint32_t, Monster_IsBoostedBy, (uint32_t player, int32_t place, uint32_t other_player, int32_t other_place)) {
    uint32_t attribute = CALL(Monster_Attribute, player, place) & 0xffff;
    if (attribute == 0 || (int32_t)attribute >= 7)
        return 0;
    if (other_place >= 5)
        return 0;
    if ((GAME_VAR(uint8_t, ADDR(Place_Flags) + (other_player & 1) * 0xd44 + other_place * 0x90) & 2) == 0)
        return 0;
    if (place >= 5)
        return 0;
    if ((GAME_VAR(uint8_t, ADDR(Place_Flags) + (player & 1) * 0xd44 + place * 0x90) & 2) == 0)
        return 0;
    uint32_t entry = ADDR(Monster_FieldAttributeBoosts2);
    uint32_t boost = ADDR(Monster_FieldAttributeBoosts2) + attribute * 2;
    do {
        int32_t spell_id = (int32_t)GAME_VAR(int16_t, entry);
        uint32_t active = CALL(Place_HasActive, other_player, other_place, spell_id);
        if (active != 0 && GAME_VAR(int16_t, boost) != 0)
            return 1;
        entry += 0x10;
        boost += 0x10;
    } while ((int32_t)entry < ADDR(Duel_KeyCardKinds));
    return 0;
}
