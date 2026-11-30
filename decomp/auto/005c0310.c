#include "../decomp.h"

/* releases the global object at 0xa5387c (deleting destructor), runs two cleanup calls, clears the flag byte */
GAME_FN(0x5c0310, CDECLCALL, uint32_t, sub_5c0310, (void)) {
    uint32_t *obj = GAME_VAR(uint32_t *, 0xa5387c);
    if (obj != NULL) {
        CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
        GAME_VAR(uint32_t *, 0xa5387c) = NULL;
    }
    CALL_CDECL(0x5c0600);
    CALL_CDECL(0x5c1280);
    GAME_VAR(uint8_t, 0xa53878) = 0;
    return 1;
}
