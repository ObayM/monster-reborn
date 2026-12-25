#include "../decomp.h"

static void Str_Release_44aff0(uint32_t text) {
    if (text == 0) return;
    uint8_t *shared = (uint8_t *)text - 1;
    if (*shared == 0 || *shared == 0xff) CALL(Mem_Free, shared);
    else --*shared;
}

/* empties the buffer, writes everything into it and saves it to the file named by the by-value string p0..p3 */
GAME_FN(0x44aff0, THISCALL, uint32_t, DeckStore_SaveReplay,
        (uint8_t *self, uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t *path = STACK_ARGS(uint32_t, 0);
    uint8_t *buffer = self + 0x14;
    uint32_t copy[4] = { 0 };

    CALL(ByteBuffer_BeginWrite, buffer);
    FIELD(uint8_t, buffer, 0x14) = 1;
    FIELD(uint32_t, buffer, 0x18) = 0;
    FIELD(uint32_t, buffer, 0xc) = FIELD(uint32_t, buffer, 8);

    if (CALL(DeckStore_XferReplay, self, 0) != 0) {
        Str_Release_44aff0(path[1]);
        return 1;
    }

    *(uint8_t *)copy = (uint8_t)path[0];
    CALL(String_AssignSub, copy, path, 0, String_NoPosition);
    uint32_t failed = CALL(ByteBuffer_SaveFile, buffer, copy[0], copy[1], copy[2], copy[3]);
    CALL(ByteBuffer_BeginWrite, buffer);
    Str_Release_44aff0(path[1]);
    return failed;
}
