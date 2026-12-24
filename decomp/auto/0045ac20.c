#include "../decomp.h"

/* Builds a text sample buffer, renders it, and stores the measured rectangle into arg3. */
GAME_FN(0x45ac20, THISCALL, uint32_t, sub_45ac20,
        (uint8_t *this_, uint8_t *p1, uint32_t p2, uint32_t *p3_arg)) {
    uint8_t *f = (uint8_t *)guest_frame();
    uint32_t ebx;
    uint8_t dl;
    uint32_t val;
    uint32_t *p3;
    uint32_t a;
    uint32_t b;
    uint32_t c;

    CALL_THIS(0x560e50, f + 0x14);
    CALL_THIS(0x45aab0, this_, f + 0x20, p1, f + 0x8c);

    ebx = FIELD(uint32_t, p1, 0x20);
    *(uint32_t *)(f + 0x6c) = 1;
    *(uint32_t *)(f + 0x70) = 0;

    do {
        CALL_THIS(0x544b20, f + 0x20, ebx);
        CALL_THIS(0x545350, f + 0x20, f + 0x0c, f + 0x10);
        ebx--;
    } while ((int32_t)*(uint32_t *)(f + 0x0c) >= (int32_t)FIELD(uint32_t, p1, 0x04));

    dl = *(uint8_t *)(this_ + 0x3b0);
    f[0x88] = dl;
    val = *(uint32_t *)(f + 0x88);

    CALL_THIS(0x560ec0, f + 0x14, val);
    CALL_THIS(0x560ed0, f + 0x14);

    p3 = *(uint32_t **)(f + 0x90);
    CALL_THIS(0x4b3170, this_ + 0x3cc, f + 0x14, p3[0], p3[1], 0, 0, 0);
    CALL_THIS(0x4977d0, *(uint32_t *)(f + 0x1c), f + 0x0c, f + 0x10);

    a = p3[0] + *(uint32_t *)(f + 0x0c);
    b = *(uint32_t *)(f + 0x10);
    p3[2] = a;
    c = b + p3[1];
    *(uint32_t *)(f + 0x14) = 0x5db48c;
    p3[3] = c;

    CALL_THIS(0x544a40, f + 0x20);
    return CALL_THIS(0x4969f0, f + 0x14);
}
