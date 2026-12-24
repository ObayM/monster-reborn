#include <math.h>
#include "../pictures.h"

/* draws the part of a picture inside a circle: size and centre move from the middle of the screen to (x, y) as t goes to 0x100 */
struct rect { int left, top, right, bottom; };
GAME_FN(0x424a30, CDECLCALL, uint32_t, DrawCircle_424a30, (uint32_t dst, uint32_t src, int x, int y, int size, int t))
{
    int across = ((size - 500) * t * 2 + 256000) / 256, cx = ((x - 400) * t + 102400) / 256, cy = ((y - 300) * t + 76800) / 256;
    int square = across * across / 4;
    for (int row = cy - across / 2; row <= cy; row++) {
        struct rect clip;
        int w = (int)(int64_t)(2 * sqrtl(square - (row - cy) * (row - cy))), left = cx - w / 2;
        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), &clip, left, row, left + w, row + 1);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dst, 0), 0xc), dst, src, 0, 0, 0, 0, &clip);
        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), &clip, left, 2 * cy - row, left + w, 2 * cy - row + 1);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dst, 0), 0xc), dst, src, 0, 0, 0, 0, &clip);
    }
    return 0;
}
