#include "../decomp.h"

/* initializes two interface objects via COM-style (stdcall, this-on-stack) virtual calls */
GAME_FN(0x54c030, THISCALL, uint32_t, Movie_AddStreams, (uint8_t *self)) {
    uint32_t obj, vt, obj2, vt2, ret;

    obj = *(uint32_t *)(self + 0x1a8);
    vt = *(uint32_t *)obj;
    ret = CALL_STD(*(uint32_t *)(vt + 0x3c), obj, GAME_VAR(uint32_t, 0x5f6d38), (uint32_t)0x5deb10, 0u, 0u);

    obj = *(uint32_t *)(self + 0x1a8);
    vt = *(uint32_t *)obj;
    ret = CALL_STD(*(uint32_t *)(vt + 0x3c), obj, 0u, (uint32_t)0x5deb00, 1u, 0u);

    obj = *(uint32_t *)(self + 0x1a8);
    vt = *(uint32_t *)obj;
    ret = CALL_STD(*(uint32_t *)vt, obj, (uint32_t)0x5dea80, (uint32_t)(uintptr_t)(self + 0x1ac));

    obj2 = *(uint32_t *)(self + 0x1ac);
    vt2 = *(uint32_t *)obj2;
    ret = CALL_STD(*(uint32_t *)(vt2 + 0x10), obj2, (uint32_t)0x5deb10, (uint32_t)(uintptr_t)(self + 0x1b0));
    return ret;
}
