#include "../types/asset_list.h"

/* puts a fresh Mem_Alloc(size) block into self->data, releasing the old block if it was owned.
 * When self is the local stack buffer, the new block is not stored and gets freed again */
GAME_FN(0x549cf0, THISCALL, void, ByteArray_Alloc, (OwnedArray *self, uint32_t size)) {
    uint8_t stack_buffer[12]; /* only its address is compared, matching a local object of the caller */
    void *data = (void *)CALL(Mem_Alloc, size);

    if (self == (OwnedArray *)stack_buffer) {
        if (data != 0) CALL(Mem_Free, data);
        return;
    }
    if (self->data != 0 && self->owns != 0) {
        CALL(Mem_Free, self->data);
        self->owns = 0;
    }
    self->data = data;
    self->owns = 1;
}
