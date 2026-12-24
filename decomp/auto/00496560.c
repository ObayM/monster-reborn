#include "../decomp.h"

/* what the processor can do: 1 is older than a Pentium, 2 has no MMX, 3 has it, 4 has conditional moves too.
 * The original asks the processor, but everything made since 1997 is a 4 */
GAME_FN(0x496560, CDECLCALL, uint32_t, processor_496560, (void)) {
    if (!GAME_VAR(uint32_t, 0x5f351c)) GAME_VAR(uint32_t, 0x5f351c) = 4;
    return GAME_VAR(uint32_t, 0x5f351c);
}
