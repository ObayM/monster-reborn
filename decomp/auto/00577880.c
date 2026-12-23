#include "../decomp.h"

/* tests whether the bit selected by two nibble indices is set in the game's bit data */
GAME_FN(0x577880, CDECLCALL, uint32_t, BitFlag_Test_577880, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    uint32_t shift = ((param2 << 4) + param3) & 31u;
    uint32_t mask = 1u << shift;
    uint32_t value = CALL_CDECL(0x576940, param1, mask);
    return (value & mask) != 0 ? 1u : 0u;
}
