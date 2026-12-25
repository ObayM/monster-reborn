#include "../decomp.h"

/* True once the connection knows both players. */
GAME_FN(0x444220, CDECLCALL, uint32_t, NetPeer_HasBothPlayers, (void)) {
    return FIELD(uint32_t, (uint8_t *)(uint32_t)Net_Object, 0x44) == 2;
}
