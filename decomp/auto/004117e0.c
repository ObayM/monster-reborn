#include "../types/keys.h"

/* periodically formats and draws the current FPS counter */
GAME_FN(0x4117e0, THISCALL, void, FPS_Draw, (uint8_t *self, uint32_t hdc)) {
    char text[64]; /* 0x40 bytes on the stack */

    uint32_t pressed = CALL(Keys_IsPressed, (uint32_t)Keys_Object, KEY_SHIFT);
    if ((uint8_t)pressed != 0) {
        FPS_IsShown = (FPS_IsShown == 0);
    }

    if (FPS_IsShown != 0) {
        uint32_t rate = CALL(Pace_GetRate, FIELD(uint32_t, self, 0x5c));
        uint32_t estimate = CALL(Pace_EstimateFps, FIELD(uint32_t, self, 0x5c));
        int32_t shown = ((int32_t)estimate < (int32_t)rate) ? (int32_t)estimate : (int32_t)rate;

        WIN32_CDECL(wsprintfA,
                   (uint32_t)text,
                   (uint32_t)STR(0x5eb734, "FPS:%d/%d"),
                   (uint32_t)shown,
                   rate);

        CALL(String_Format, (uint32_t)(self + 0x10), (uint32_t)text);

        CALL(Font_DrawText, self + 0x10, hdc, 0, 0);
    }
}
