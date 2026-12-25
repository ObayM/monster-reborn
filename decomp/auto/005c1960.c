#include "../decomp.h"

/* updates a countdown/step value from a global object's virtual getters; always returns 1 */
GAME_FN(0x5c1960, CDECLCALL, uint8_t, Music_StartFade, (int32_t *param_1)) {
    int32_t n = *param_1;
    uint32_t *obj = GAME_VAR(uint32_t *, ADDR(Music_Stream));
    int32_t v;

    if (obj == NULL) return 1;
    if ((uint8_t)CALL_THIS(((uint32_t *)*obj)[0x1c / 4], obj) == 0) return 1;
    {
        uint32_t cur = Music_FadeFrames;
        if (cur != 0 && cur < (uint32_t)(n + 1)) return 1;
    }
    if (n < 5) n = 5;
    obj = GAME_VAR(uint32_t *, ADDR(Music_Stream));
    if (obj == NULL) {
        v = 0;
    } else {
        v = (int32_t)CALL_THIS(((uint32_t *)*obj)[0x38 / 4], obj);
        if (v <= -5000) {
            CALL(Audio_StopMusic);
            return 1;
        }
    }
    GAME_VAR(int32_t, ADDR(Music_FadeFrames)) = n + 1;
    GAME_VAR(int32_t, ADDR(Music_FadeStep)) = (-5000 - v) / n;
    return 1;
}
