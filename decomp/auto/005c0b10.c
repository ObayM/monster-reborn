#include "../decomp.h"

/* Stops the sound and drops its fade. */
GAME_FN(0x5c0b10, CDECLCALL, uint8_t, Sfx_StopEntry, (uint32_t **slot))
{
    uint32_t *node = *slot;
    if (!node) return 0;
    uint32_t *obj = (uint32_t *)node[1];
    uint32_t busy = CALL_THIS(FIELD(uint32_t, *obj, 0x14), obj);
    uint32_t *copy = node;
    CALL(Sfx_ClearTimers, &copy);
    return !busy;
}
