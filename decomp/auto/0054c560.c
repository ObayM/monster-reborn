#include "../decomp.h"

/* resets a few flags and releases up to five owned sub-objects */
GAME_FN(0x54c560, THISCALL, uint32_t, sub_54c560_ADDR, (uint8_t *self)) {
    uint32_t vtable = *(uint32_t *)self;
    CALL_THIS(*(uint32_t *)(vtable + 0x14), self);

    vtable = *(uint32_t *)self;
    uint8_t *pbyte = (uint8_t *)CALL_THIS(*(uint32_t *)(vtable + 0x48), self);
    *pbyte = 0;

    uint8_t *p = *(uint8_t **)(self + 0x1b8);
    self[0x12d] = 0;
    self[0x194] = 0;
    self[0x195] = 0;

    if (p != 0) {
        uint32_t vt = *(uint32_t *)p;
        CALL_STD(*(uint32_t *)(vt + 0x1c), p, 7u, 0xffffffffu);
    }

    p = *(uint8_t **)(self + 0x1b8);
    if (p != 0) {
        uint32_t vt = *(uint32_t *)p;
        CALL_STD(*(uint32_t *)(vt + 8), p);
        *(uint32_t *)(self + 0x1b8) = 0;
    }

    p = *(uint8_t **)(self + 0x1b4);
    if (p != 0) {
        uint32_t vt = *(uint32_t *)p;
        CALL_STD(*(uint32_t *)(vt + 8), p);
        *(uint32_t *)(self + 0x1b4) = 0;
    }

    p = *(uint8_t **)(self + 0x1bc);
    if (p != 0) {
        uint32_t vt = *(uint32_t *)p;
        CALL_STD(*(uint32_t *)(vt + 8), p);
        *(uint32_t *)(self + 0x1bc) = 0;
    }

    p = *(uint8_t **)(self + 0x1b0);
    if (p != 0) {
        uint32_t vt = *(uint32_t *)p;
        CALL_STD(*(uint32_t *)(vt + 8), p);
        *(uint32_t *)(self + 0x1b0) = 0;
    }

    p = *(uint8_t **)(self + 0x1ac);
    if (p != 0) {
        uint32_t vt = *(uint32_t *)p;
        CALL_STD(*(uint32_t *)(vt + 8), p);
        *(uint32_t *)(self + 0x1ac) = 0;
    }

    return 0;
}
