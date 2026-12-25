#include "../decomp.h"

/* the holder: a flag saying an object is there, and the object itself */
typedef struct WipeNoise {
    uint8_t filled;         /* 0x00 */
    uint8_t *noise;         /* 0x04 */
} WipeNoise;

/* Frees the noise if it was there, then makes 0x100 bytes of it again. */
GAME_FN(0x55c020, THISCALL, void, WipeNoise_Create, (WipeNoise *self))
{
    uint8_t filled = self->filled;
    self->filled = 0;
    if (filled) {
        uint8_t *old = self->noise;
        self->noise = NULL;
        CALL(Mem_Free, old);
    } else {
        self->noise = NULL;
    }

    uint8_t *mem = (uint8_t *)CALL(Mem_Alloc, 0x100);
    if (!mem) {
        self->filled = 1;
        self->noise = NULL;
        return;
    }
    self->noise = (uint8_t *)CALL(Wipe_FillNoise, mem);
    self->filled = 1;
}
