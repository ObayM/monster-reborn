#include "../types/crt_file.h"

/* Locks the stream, formats the output, then updates the stream state and unlocks it */
GAME_FN(0x5c572b, CDECLCALL, int32_t, Output_Printf, (CrtFile *stream, const uint8_t *fmt, uint32_t arg3)) {
    CALL(CRT_LockFile, stream);
    uint32_t state = CALL(Stream_Init, stream);
    int32_t result = (int32_t)CALL(Output_PrintfCore, stream, fmt, STACK_ARGS(uint32_t, 2));
    CALL(CrtFile_Reset, state, stream);
    CALL(CRT_UnlockFile, stream);
    return result;
}
