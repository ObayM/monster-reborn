#include "../decomp.h"

/* Get primary monitor width and height in pixels */
GAME_FN(0x566c70, CDECLCALL, void, GetScreenResolution_566c70, (int32_t *width, int32_t *height)) {
    *width = CALL_STD(GAME_VAR(uint32_t, 0x5da2d0), 0);
    *height = CALL_STD(GAME_VAR(uint32_t, 0x5da2d0), 1);
}
