#include "../decomp.h"

/* adjusts this by the offset stored before it and forwards a virtual call */
GAME_FN(0x492c30, THISCALL, uint32_t, WavFile_SeekThunk, (uint8_t *self, uint32_t arg)) {
    uint32_t adjusted = (uint32_t)(uintptr_t)self - (uint32_t)*(int32_t *)(self - 4);
    uint8_t *target = (uint8_t *)(uintptr_t)(adjusted - 0x34);
    uint32_t vtable = *(uint32_t *)target;
    uint32_t fn = *(uint32_t *)(uintptr_t)(vtable + 0x10);
    return CALL_THIS(fn, target, arg);
}
