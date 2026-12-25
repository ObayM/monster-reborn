#include "../types/duel.h"

/* Magicians Valkyria: an attack on her can be turned on another of the owner's monsters */
GAME_FN(0x57bd30, CDECLCALL, uint32_t, Target_MagiciansValkyria, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = spot >> 8 & 0xff;

    if ((int32_t)place >= 5)
        return 0;
    if (effect->player != player)
        return 0;
    if (CALL(Place_CanBeTargeted, player, place) == 0)
        return 0;
    return (uint16_t)spot != (uint16_t)(effect->value >> 16);
}
