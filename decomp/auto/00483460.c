#include "../decomp.h"

/* Loads another file and blocks saving over the usual one. */
GAME_FN(0x483460, THISCALL, uint32_t, SaveFile_LoadFrom, (uint32_t *self, uint32_t arg)) {
    uint32_t r = CALL(SaveFile_Read, self, arg, 0);
    if (r == 0) {
        *(uint8_t *)((uint8_t *)self + 0x31) = 1;
        return 0;
    }
    return 1;
}
