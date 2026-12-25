#include "../decomp.h"

/* resets a container object: sets vtable, frees the buffer at +8 and clears the fields */
GAME_FN(0x40f9b0, THISCALL, void, Buffer_Destruct, (void *self)) {
    FIELD(uint32_t, self, 0) = ADDR(Buffer_Vtable);
    CALL(Mem_Free, FIELD(uint32_t, self, 8));
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
}
