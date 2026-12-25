#include "../decomp.h"

/* destructor: resets vtable, releases a refcounted buffer, clears three fields, and runs base cleanup */
GAME_FN(0x4100a0, THISCALL, uint32_t, SaveFile_Destruct, (uint32_t *self)) {
    uint32_t p;

    self[0] = ADDR(SaveFile_Vtable);
    CALL(GameFile_Close, self);

    p = self[0xe];
    if (p != 0) {
        uint8_t ref = *(uint8_t *)(p - 1);
        if (ref == 0 || ref == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(ref - 1);
        }
    }

    self[0xe] = 0;
    self[0xf] = 0;
    self[0x10] = 0;

    return CALL(GameFile_Destruct, self);
}
