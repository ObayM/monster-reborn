#include "../decomp.h"

/* returns 0 only when the global object is active, mode is 2, and the check at Music_StartFade fails */
GAME_FN(0x5c1570, CDECLCALL, uint32_t, Music_FadeOutMusicGroup, (uint32_t param_1)) {
    uint32_t obj = Music_Stream;
    if (obj != 0) {
        uint32_t *vtbl = *(uint32_t **)obj;
        uint32_t r = CALL_THIS(vtbl[7], obj);
        if ((r & 0xff) != 0 && GAME_VAR(int32_t, ADDR(Music_Group)) == 2) {
            r = CALL(Music_StartFade, param_1);
            if ((r & 0xff) == 0) {
                return r;
            }
        }
    }
    return 1;
}
