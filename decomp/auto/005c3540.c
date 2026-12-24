#include "../decomp.h"

/* the runtime's handler while it unwinds: a second unwind takes over from the first */
GAME_FN(0x5c3540, CDECLCALL, uint32_t, UnwindHandler_5c3540, (uint8_t *record, uint32_t frame, uint32_t context, uint32_t *dispatcher))
{
    if (!(FIELD(uint32_t, record, 4) & 6)) return 1;
    *dispatcher = frame;
    return 3;
}
