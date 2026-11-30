#include "../decomp.h"

/* dispatches a handle by its top nibble (1 or 2) to the matching handler; returns 1 if the subsystem is inactive */
GAME_FN(0x5c0490, CDECLCALL, uint32_t, Handle_Dispatch_5c0490, (uint32_t handle)) {
    if (GAME_VAR(uint8_t, 0xa53878) == 0) {
        return 1;
    }
    uint32_t top = handle & 0xf0000000;
    if (top == 0x10000000) {
        return CALL_CDECL(0x5c0a40, &handle);
    }
    if (top == 0x20000000) {
        return CALL_CDECL(0x5c15e0, &handle);
    }
    return 0;
}
