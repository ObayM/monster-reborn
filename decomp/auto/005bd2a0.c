#include "../decomp.h"

/* builds a 6-byte packet {0xf005, u16 value low, u16 value high} and sends it via a game routine */
GAME_FN(0x5bd2a0, CDECLCALL, uint32_t, Net_SendCmd_f005, (void)) {
    uint32_t v = CALL(GetGlobal_5f3290);
    GAME_VAR(uint16_t, 0xa58162) = (uint16_t)v;
    GAME_VAR(uint16_t, Net_Outgoing) = 0xf005;
    GAME_VAR(uint16_t, 0xa58164) = (uint16_t)(v >> 16);
    return CALL(Net_SendPacket, (uint32_t)0xa58160, (uint32_t)6);
}
