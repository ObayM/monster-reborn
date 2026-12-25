#include "../types/std.h"

/* src shows inside a circle that grows from the center toward a point. */
GAME_FN(0x424a30, CDECLCALL, uint32_t, Transition_DrawCircle, (uint32_t dst, uint32_t src, int x, int y, int size, int t))
{
    int across = ((size - 500) * t * 2 + 256000) / 256;
    int cx = ((x - 400) * t + 102400) / 256;
    int cy = ((y - 300) * t + 76800) / 256;
    int square = across * across / 4;

    for (int row = cy - across / 2; row <= cy; row++) {
        int32_t clip[4];
        int w = (int)(int64_t)(2 * sqrtl(square - (row - cy) * (row - cy)));
        int left = cx - w / 2;

        WIN32(SetRect, clip, left, row, left + w, row + 1);
        VCALL(dst, 0xc, src, 0, 0, 0, 0, clip);
        WIN32(SetRect, clip, left, 2 * cy - row, left + w, 2 * cy - row + 1);
        VCALL(dst, 0xc, src, 0, 0, 0, 0, clip);
    }
    return 0;
}
