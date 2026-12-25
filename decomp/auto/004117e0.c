#include "../decomp.h"

/* periodically formats and draws the current FPS counter */
GAME_FN(0x4117e0, THISCALL, void, FPS_Draw, (uint8_t *self, uint32_t param_2)) {
    char text[64]; /* 0x40 bytes on the stack */

    uint32_t enabled = CALL(Keys_IsPressed, GAME_VAR(uint32_t, Keys_Object), 0x15);
    if ((uint8_t)enabled != 0) {
        GAME_VAR(uint8_t, 0x5f2fbe) = (GAME_VAR(uint8_t, 0x5f2fbe) == 0);
    }

    if (GAME_VAR(uint8_t, 0x5f2fbe) != 0) {
        uint32_t fps1 = CALL(First_545720, FIELD(uint32_t, self, 0x5c));
        uint32_t fps2 = CALL(sub_5458c0, FIELD(uint32_t, self, 0x5c));
        int32_t shown = ((int32_t)fps2 < (int32_t)fps1) ? (int32_t)fps2 : (int32_t)fps1;

        CALL_CDECL(GAME_VAR(uint32_t, 0x5da2b4),
                   (uint32_t)text,
                   (uint32_t)0x5eb734,
                   (uint32_t)shown,
                   fps1);

        CALL(Str_Format, (uint32_t)(self + 0x10), (uint32_t)text);

        CALL(Font_DrawText, self + 0x10, param_2, 0, 0);
    }
}
