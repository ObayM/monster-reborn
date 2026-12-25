#include "../decomp.h"

/* Reads a save from a path into Save_Data, returns 0 on success. */
GAME_FN(0x4832c0, THISCALL, uint32_t, SaveFile_Read, (uint32_t *self, uint32_t arg1, uint32_t arg2)) {
    uint32_t r;
    uint32_t buf;
    uint32_t bufcopy;
    uint32_t size;
    uint32_t *mgr;
    uint32_t *mgrvt;
    uint32_t name;

    r = CALL_THIS(((uint32_t *)self[0])[0x1c / 4], self, arg1);
    if (r != 0) {
        return r;
    }
    size = 0x1190;
    buf = CALL(Mem_Alloc, 0x1190);
    mgr = GAME_VAR(uint32_t *, ADDR(Cipher_Object));
    mgrvt = (uint32_t *)mgr[0];
    name = CALL_THIS(((uint32_t *)self[0])[0x2c / 4], self);
    if (CALL_THIS(mgrvt[1], mgr, name, size, buf) == 0) {
        uint32_t *obj;
        uint32_t r2;
        bufcopy = buf;
        obj = GAME_VAR(uint32_t *, ADDR(RunStamp_Instance));
        r2 = CALL_THIS(((uint32_t *)obj[0])[1], obj, (uint32_t)(uintptr_t)&bufcopy, (uint32_t)(uintptr_t)&size);
        if (r2 == 0 || (uint8_t)arg2 == 0) {
            uint32_t *src = (uint32_t *)(uintptr_t)bufcopy;
            uint32_t *dst = (uint32_t *)ADDR(Save_Data);
            int i;
            for (i = 0; i < 0x462; i++) {
                dst[i] = src[i];
            }
            CALL(Mem_Free, buf);
            return r;
        }
    }
    CALL(Mem_Free, buf);
    return 1;
}
