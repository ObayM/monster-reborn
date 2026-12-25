#include "../decomp.h"

GAME_FN(0x566c70, CDECLCALL, void, Screen_GetSize, (int32_t *width, int32_t *height)) {
    *width = CALL_STD(GAME_VAR(uint32_t, 0x5da2d0), 0);
    *height = CALL_STD(GAME_VAR(uint32_t, 0x5da2d0), 1);
}
