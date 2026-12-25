#include "../decomp.h"

/* what the processor can do: 1 is older than a Pentium, 2 has no MMX, 3 has it, 4 has conditional moves too.
 * The original asks the processor, but everything made since 1997 is a 4 */
GAME_FN(0x496560, CDECLCALL, uint32_t, Processor_GetLevel, (void)) {
    if (!Processor_Level)
        Processor_Level = 4;
    return Processor_Level;
}
