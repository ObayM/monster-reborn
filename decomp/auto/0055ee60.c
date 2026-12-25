#include "../decomp.h"

/* play position of the sound buffer, or -1 */
GAME_FN(0x55ee60, THISCALL, uint32_t, Sound_GetPlayPosition, (uint8_t *self))
{
    uint32_t *obj = FIELD(uint32_t *, self, 4), play, write;
    if (!obj || !FIELD(uint32_t, self, 0x20)) return 0xffffffff;
    if (CALL_STD(FIELD(uint32_t, *obj, 0x10), obj, &play, &write)) return 0xffffffff;
    return play;
}
