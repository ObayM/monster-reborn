#include "../decomp.h"

/* Locks a stream, formats output, then updates the stream state and unlocks it */
GAME_FN(0x5c572b, CDECLCALL, int32_t, Output_Printf_5c572b, (uint32_t stream, const uint8_t *fmt, uint32_t arg3)) {
    CALL_CDECL(0x5cae9b, stream);
    uint32_t state = CALL_CDECL(0x5cb2ca, stream);
    int32_t result = (int32_t)CALL_CDECL(0x5c7c96, stream, fmt, STACK_ARGS(uint32_t, 2));
    CALL_CDECL(0x5cb357, state, stream);
    CALL_CDECL(0x5caeed, stream);
    return result;
}
