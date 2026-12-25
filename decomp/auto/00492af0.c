#include "../decomp.h"

GAME_FN(0x492af0, THISCALL, uint32_t, sub_492af0, (uint32_t self, uint32_t param)) {
    uint32_t base = self - *(uint32_t *)(uintptr_t)(self - 4);
    uint32_t obj = base - 0x54;

    CALL(sub_492b30, base);
    *(uint32_t *)(uintptr_t)base = STR(0x5dc034, "$<\\");
    if ((param & 0xff) & 1) {
        CALL(sub_54a2d0, obj);
    }
    return obj;
}
