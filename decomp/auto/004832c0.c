#include "../decomp.h"

/* Reads a save from a path into Save_Data, returns 0 on success. */
GAME_FN(0x4832c0, THISCALL, uint32_t, SaveFile_Read, (uint32_t *self, uint32_t arg1, uint32_t arg2)) {
    uint32_t result;
    uint32_t buffer;
    uint32_t data;
    uint32_t size;
    uint32_t *cipher;
    uint32_t *cipher_vtable;
    uint32_t key;

    result = CALL_THIS(((uint32_t *)self[0])[0x1c / 4], self, arg1);
    if (result != 0) {
        return result;
    }
    size = 0x1190;
    buffer = CALL(Mem_Alloc, 0x1190);
    cipher = GAME_VAR(uint32_t *, ADDR(Cipher_Object));
    cipher_vtable = (uint32_t *)cipher[0];
    key = CALL_THIS(((uint32_t *)self[0])[0x2c / 4], self);
    if (CALL_THIS(cipher_vtable[1], cipher, key, size, buffer) == 0) {
        uint32_t *stamp;
        uint32_t stamp_result;
        data = buffer;
        stamp = GAME_VAR(uint32_t *, ADDR(RunStamp_Instance));
        stamp_result = CALL_THIS(((uint32_t *)stamp[0])[1], stamp, (uint32_t)(uintptr_t)&data, (uint32_t)(uintptr_t)&size);
        if (stamp_result == 0 || (uint8_t)arg2 == 0) {
            uint32_t *src = (uint32_t *)(uintptr_t)data;
            uint32_t *dst = (uint32_t *)ADDR(Save_Data);
            int i;
            for (i = 0; i < 0x462; i++) {
                dst[i] = src[i];
            }
            CALL(Mem_Free, buffer);
            return result;
        }
    }
    CALL(Mem_Free, buffer);
    return 1;
}
