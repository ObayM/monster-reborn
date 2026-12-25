#include "../cards.h"

/* Unpacks one target entry: its low nibble stays, the high one moves up to the serial bits. */
GAME_FN(0x583440, CDECLCALL, uint32_t, Effect_GetTarget, (const uint8_t *base, uint32_t index)) {
    uint32_t packed = base[index * 2 + 6];
    return ((packed << 4) | packed) & 0xf0f;
}
