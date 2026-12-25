#include "../types/duel.h"

GAME_FN(0x57aa30, CDECLCALL, uint32_t, Target_Milla, (const Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    if (player == effect->player)
        return 0;

    Place *target = PLACE_OF(player, (spot >> 8) & 0xff);
    if (target->card.id == 0)
        return 0;
    return !target->face_up;
}
