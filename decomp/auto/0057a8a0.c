#include "../types/duel.h"

/* Raigeki: every monster of the other player */
GAME_FN(0x57a8a0, CDECLCALL, uint32_t, Target_Raigeki, (const Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if (player == effect->player)
        return 0;
    if (place >= 5)
        return 0;
    if ((uint16_t)CALL(Card_Type, ((uint32_t)(uintptr_t)effect & 0xffff0000) | effect->id) == TYPE_SPELL
        && CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0;

    return PLACE_OF(player, place)->card.id != 0;
}
