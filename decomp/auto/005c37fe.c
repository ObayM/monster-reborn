#include "../decomp.h"

/* appends a value to the exit function table, growing it by 0x10 bytes when full; returns the value or 0 on failure */
GAME_FN(0x5c37fe, CDECLCALL, uint32_t, Exit_AddFunction, (uint32_t value)) {
    uint32_t ret;
    uint32_t room;
    uint32_t end;

    CALL(Crt_LockExit);
    room = CALL(Crt_Msize, Exit_TableStart);
    end = Exit_TableEnd;
    if (room < end - Exit_TableStart + 4) {
        uint32_t old_room = CALL(Crt_Msize, Exit_TableStart);
        uint32_t grown = CALL(Crt_Realloc, Exit_TableStart, old_room + 0x10);
        if (grown == 0) {
            ret = 0;
            CALL(Crt_UnlockExit);
            return ret;
        }
        int32_t moved = (int32_t)(Exit_TableEnd - Exit_TableStart);
        Exit_TableStart = grown;
        end = grown + (uint32_t)(moved >> 2) * 4;
        Exit_TableEnd = end;
    }
    *(uint32_t *)end = value;
    Exit_TableEnd += 4;
    ret = value;
    CALL(Crt_UnlockExit);
    return ret;
}
