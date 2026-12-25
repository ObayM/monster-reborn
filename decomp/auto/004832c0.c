#include "../types/deck_store.h"

/* Reads a save from a path into Save_Data, returns 0 on success. */
GAME_FN(0x4832c0, THISCALL, uint32_t, SaveFile_Read, (SaveFile *self, uint32_t path, uint32_t arg2)) {
    uint32_t result = VCALL(self, 0x1c, path);
    if (result != 0) {
        return result;
    }
    uint32_t size = 0x1190;
    uint32_t *buffer = (uint32_t *)CALL(Mem_Alloc, 0x1190);
    void *cipher = (void *)Cipher_Object;
    uint32_t *cipher_vtable = FIELD(uint32_t *, cipher, 0);
    uint32_t key = VCALL(self, 0x2c);
    if (CALL_THIS(cipher_vtable[1], cipher, key, size, buffer) == 0) {
        uint32_t *data = buffer;
        void *stamp = (void *)RunStamp_Instance;
        uint32_t stamp_result = VCALL(stamp, 0x4, &data, &size);
        if (stamp_result == 0 || (uint8_t)arg2 == 0) {
            uint32_t *src = data;
            uint32_t *dst = (uint32_t *)&Save_Data;
            for (int i = 0; i < 0x462; i++) {
                dst[i] = src[i];
            }
            CALL(Mem_Free, buffer);
            return result;
        }
    }
    CALL(Mem_Free, buffer);
    return 1;
}
