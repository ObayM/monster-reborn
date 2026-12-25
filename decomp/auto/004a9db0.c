#include "../decomp.h"

/* destructor: sets vtable, clears the container at Surface_Registry over the range from the iterator, releases the refcounted buffer at +0x48, resets vtable */
GAME_FN(0x4a9db0, THISCALL, void, Surface_Destruct, (uint32_t *self)) {
    uint32_t it[3];
    uint32_t out14;
    uint32_t out10;
    uint32_t endv;
    uint32_t cur;
    uint32_t buf;

    self[0] = ADDR(Surface_Vtable);
    it[0] = (uint32_t)(uintptr_t)self;
    it[2] = (uint32_t)(uintptr_t)self;
    endv = CALL(SurfaceSet_UpperBound, 0x5f6d78, &it[0]);
    cur = *(uint32_t *)(uintptr_t)CALL(SurfaceSet_StoreLowerBound, 0x5f6d78, &out14, &it[0]);
    it[1] = cur;
    while (it[1] != endv) {
        CALL(SurfaceSet_IterNext, &it[1]);
    }
    CALL(SurfaceSet_EraseRange, 0x5f6d78, &out10, cur, endv);
    CALL(Surface_Release, self);
    buf = self[0x12];
    if (buf != 0) {
        uint8_t c = *(uint8_t *)(uintptr_t)(buf - 1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, buf - 1);
        } else {
            *(uint8_t *)(uintptr_t)(buf - 1) = (uint8_t)(c - 1);
        }
    }
    self[0x12] = 0;
    self[0x13] = 0;
    self[0x14] = 0;
    self[0] = ADDR(Drawable_Vtable);
}
