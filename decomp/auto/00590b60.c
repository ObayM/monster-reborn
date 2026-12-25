#include "../types/duel.h"

/* Destroys the other monsters on the same player's side. */
GAME_FN(0x590b60, CDECLCALL, uint16_t, Run_LastWarrior, (Effect *effect)) {
    uint32_t side = effect->player << 4;
    uint32_t place_bit = (effect->place + side) & 31;
    CALL(Field_DestroyBy, effect, (0x1f << side) & ~(1u << place_bit));
    return 0;
}
