#include "../decomp.h"

/* releases the global object at Audio_SpareSound (deleting destructor), runs two cleanup calls, clears the flag byte */
GAME_FN(0x5c0310, CDECLCALL, uint8_t, Audio_Shutdown, (void)) {
    uint32_t *obj = GAME_VAR(uint32_t *, ADDR(Audio_SpareSound));
    if (obj != NULL) {
        CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
        GAME_VAR(uint32_t *, ADDR(Audio_SpareSound)) = NULL;
    }
    CALL(Sfx_Shutdown);
    CALL(Music_Shutdown);
    Audio_IsReady = 0;
    return 1;
}
