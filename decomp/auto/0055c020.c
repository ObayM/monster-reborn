#include "../decomp.h"

/* the holder: a flag saying an object is there, and the object itself */
typedef struct WipeNoise {
    uint8_t filled;         /* 0x00 */
    uint8_t *noise;         /* 0x04 */
} WipeNoise;

/* resets a holder: frees the old object if one was held, then allocates 0x100 bytes and fills them with noise */
GAME_FN(0x55c020, THISCALL, void, WipeNoise_Create, (uint8_t *holder)) {
    WipeNoise *self = (WipeNoise *)holder;
    uint8_t had = self->filled;
    self->filled = 0;
    if (had != 0) {
        uint8_t *old = self->noise;
        self->noise = NULL;
        CALL(Mem_Free, old);
    } else {
        self->noise = NULL;
    }
    uint8_t *mem = (uint8_t *)CALL(Mem_Alloc, 0x100);
    if (mem != 0) {
        self->noise = (uint8_t *)CALL(Wipe_FillNoise, mem);
        self->filled = 1;
        return;
    }
    self->filled = 1;
    self->noise = NULL;
}
