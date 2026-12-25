#include "../types/duel.h"

/* only in the standby phase of its owner's turn */
GAME_FN(0x57cc80, CDECLCALL, uint32_t, Cost_JigenBakudan, (Effect *effect))
{
    uint16_t from = effect->from;
    uint8_t phase = Duel_Phase;

    if ((((uint8_t)from ^ phase) & 1) == 0 && (phase & 0xe) == 2) {
        CALL(Place_Tribute, from & 1, (from >> 1) & 0x1f);
    }
    return 1;
}
