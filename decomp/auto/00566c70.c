#include "../decomp.h"

GAME_FN(0x566c70, CDECLCALL, void, Screen_GetSize, (int32_t *width, int32_t *height)) {
    *width = WIN32(GetSystemMetrics, 0);
    *height = WIN32(GetSystemMetrics, 1);
}
