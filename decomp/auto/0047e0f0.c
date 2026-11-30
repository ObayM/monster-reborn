#include "../decomp.h"

/* computes a position from a stored packed value (x*1000+y style) plus half the size from a vtable call, then passes it to the object at 0x5f33e4 */
GAME_FN(0x47e0f0, THISCALL, uint32_t, sub_47e0f0_47e0f0, (uint8_t *self, int32_t idx)) {
    int32_t a, b;
    int32_t packed = FIELD(int32_t, FIELD(uint8_t *, self, 0x384), idx * 8 + 4);
    uint8_t *objA = FIELD(uint8_t *, self, 0x3cc);
    CALL_THIS(FIELD(uint32_t *, objA, 0)[0], objA, &idx);
    uint8_t *sub = self + 0x37c;
    CALL_THIS(FIELD(uint32_t *, sub, 0)[2], sub, idx, 0xffffffff);
    FIELD(uint32_t, FIELD(uint8_t *, self, 0x3a4), idx * 4) = 0;
    uint8_t *objB = FIELD(uint8_t *, FIELD(uint8_t *, self, 0x3dc), idx * 8 + 4);
    CALL_THIS(FIELD(uint32_t *, objB, 0)[0x38 / 4], objB, &a, &b);
    int32_t x = packed / 1000 + a / 2;
    int32_t y = packed % 1000 + b / 2;
    return CALL_THIS(0x47fc80, GAME_VAR(uint32_t, 0x5f33e4), x, y);
}
