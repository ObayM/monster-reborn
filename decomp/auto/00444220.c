#include "../decomp.h"

/* checks whether the field at offset 0x44 of the object pointed to by global Net_Object equals 2 */
GAME_FN(0x444220, CDECLCALL, uint32_t, NetPeer_HasBothPlayers, (void)) {
    uint8_t *p = (uint8_t *)(uint32_t)Net_Object;
    return FIELD(uint32_t, p, 0x44) == 2;
}
