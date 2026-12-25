#include "../decomp.h"

/* destroys one place's card through Field_Destroy and tells whether it went */
GAME_FN(0x577840, CDECLCALL, uint32_t, Place_Destroy, (uint32_t player, uint32_t place, uint32_t destroyer, uint32_t card)) {
    uint32_t mask = 1u << (((player << 4) + place) & 31u);
    uint32_t sent = CALL(Field_Destroy, player ^ destroyer, card, mask);
    return (sent & mask) ? 1u : 0u;
}
