#include "../decomp.h"

/* checks that the object is set up, then runs two validation/step calls on it */
GAME_FN(0x5c08d0, CDECLCALL, uint32_t, Sfx_FadeOutEntry, (uint32_t *param_1, uint32_t param_2)) {
    if (*param_1 == 0) {
        return 0;
    }
    if ((CALL(Sfx_IsEntryValid, param_1) & 0xff) == 0) {
        return 0;
    }
    return (CALL(Sfx_StartFade, param_1, param_2) & 0xff) != 0;
}
