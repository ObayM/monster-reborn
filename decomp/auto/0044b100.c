#include "../decomp.h"

/* copies a substring of a by-value string argument into a temporary string, forwards it, then releases the argument's refcounted buffer */
GAME_FN(0x44b100, THISCALL, uint32_t, DeckStore_LoadReplay,
        (uint32_t self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5))
{
    uint32_t *str = STACK_ARGS(uint32_t, 0);   /* the by-value string */
    uint32_t copy[4];
    uint32_t edi;

    *(uint8_t *)copy = (uint8_t)arg1;   /* its allocator byte; the other three stay unset */
    copy[1] = 0;
    copy[2] = 0;
    copy[3] = 0;
    CALL(String_AssignSub, copy, str, 0, String_NoPosition);

    edi = CALL(ByteBuffer_LoadFile, self + 0x14, copy[0], copy[1], copy[2], copy[3]);

    if (edi == 0) {
        *(uint8_t *)(self + 0x28) = 0;
        *(uint32_t *)(self + 0x2c) = 0;
        edi = CALL(DeckStore_XferReplay, self, arg5);
        if (edi == 0) {
            uint32_t v = *(uint32_t *)(self + 0x8);
            *(uint8_t *)(self + 0x8c) = 1;
            *(uint32_t *)(self + 0x30) = v;
        }
    }

    CALL(ByteBuffer_BeginWrite, self + 0x14);

    uint32_t refptr = str[1];
    if (refptr != 0) {
        uint8_t c = *(uint8_t *)(refptr - 1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, refptr - 1);
        } else {
            *(uint8_t *)(refptr - 1) = (uint8_t)(c - 1);
        }
    }

    return edi;
}
