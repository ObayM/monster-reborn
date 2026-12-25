#include "../decomp.h"

/* resets state globals and deletes the global object at Music_Stream */
GAME_FN(0x5c1a00, CDECLCALL, uint32_t, Audio_DeleteMusic, (void)) {
    void **obj = GAME_VAR(void **, ADDR(Music_Stream));
    Music_Current = (Music *)(0);
    Music_FadeFrames = 0;
    Music_FadeStep = 0;
    if (obj) {
        CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
        GAME_VAR(void **, ADDR(Music_Stream)) = NULL;
    }
    return 1;
}
