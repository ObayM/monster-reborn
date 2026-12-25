#include "../decomp.h"

/* shutdown: calls cleanup, frees the global buffer, clears state, returns 1 in AL */
GAME_FN(0x5c1280, CDECLCALL, uint32_t, Music_Shutdown, (void)) {
    uint32_t eax;
    CALL(Audio_DeleteMusic);
    eax = Music_Paths;
    if (eax != 0) {
        eax = CALL(Mem_Free, eax);
        Music_Paths = 0;
    }
    Music_IsReady = 0;
    return (eax & 0xffffff00u) | 1;
}
