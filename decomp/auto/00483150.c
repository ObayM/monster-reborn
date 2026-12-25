#include "../decomp.h"

/* reads a block via two global objects' vtable methods, then calls this->vtbl[1](param, buf, size) and returns its result */
GAME_FN(0x483150, THISCALL, uint32_t, SaveFile_Write, (uint32_t *self, uint32_t param)) {
    int32_t a;
    volatile uint32_t b[4];   /* list nodes, read again after each store */
    volatile uint32_t c[6];
    uint32_t size, buf, res, obj, t;

    a = 0x1188;
    b[1] = ADDR(Save_Data);
    b[0] = ADDR(SharedBytes_Vtable);
    b[3] = 0;
    b[2] = 0;
    obj = RunStamp_Instance;
    CALL_THIS(((uint32_t *)*(uint32_t *)obj)[0], obj, (uint32_t)b, (uint32_t)&a);

    t = (uint32_t)(a + 7);
    t = t + (((int32_t)t >> 31) & 7);
    size = (uint32_t)(((int32_t)t >> 3) * 9 + 4);

    c[0] = ADDR(Packet_Vtable);
    c[5] = (uint32_t)c;
    c[4] = (uint32_t)c;
    buf = CALL(Mem_Alloc, size);
    c[1] = buf;
    c[2] = 1;
    c[3] = size;

    obj = Cipher_Object;
    CALL_THIS(((uint32_t *)*(uint32_t *)obj)[0], obj, b[1], (uint32_t)a, c[1]);

    res = CALL_THIS(((uint32_t *)*self)[1], self, param, c[1], size);

    c[0] = ADDR(Packet_Vtable);
    if (c[4] != 0) {
        if (c[4] == (uint32_t)c) {
            CALL(Mem_Free, c[1]);
        } else {
            FIELD(uint32_t, c[4], 0x14) = c[5];
            FIELD(uint32_t, c[5], 0x10) = c[4];
        }
        c[5] = 0;
        c[4] = 0;
    }

    c[1] = 0;
    c[3] = 0;
    c[0] = ADDR(PacketBase_Vtable);
    b[0] = ADDR(SharedBytes_Vtable);
    if (b[2] != 0) {
        if (b[2] == (uint32_t)b) {
            CALL(Mem_Free, b[1]);
        } else {
            FIELD(uint32_t, b[2], 0xc) = b[3];
            FIELD(uint32_t, b[3], 0x8) = b[2];
        }
    }
    return res;
}
