#include "../types/duel.h"

/* Reads one byte of the target list: its low nibble is the player, its high one moves up to the serial bits. */
GAME_FN(0x583440, CDECLCALL, uint32_t, Effect_GetTarget, (const Effect *effect, uint32_t index)) {
    uint8_t packed = (uint8_t)effect->targets[index];
    return ((packed << 4) | packed) & 0xf0f;
}
