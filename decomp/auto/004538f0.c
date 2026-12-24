#include "../decomp.h"

/* computes adjusted coordinates and dispatches a virtual draw call on param_2 */
GAME_FN(0x4538f0, THISCALL, uint32_t, sub_4538f0, (uint8_t *self, uint32_t param_2)) {
    int32_t half_a = GAME_VAR(int32_t, 0x5f2ffc) / 2;
    int32_t half_b = GAME_VAR(int32_t, 0x5f3000) / 2;

    uint32_t slot;
    uint16_t word = *(uint16_t *)CALL_THIS(0x418b50, FIELD(uint32_t, self, 0x20), &slot);

    int32_t level = FIELD(int32_t, self, 0x10);
    uint32_t alpha = 0xffu - (uint32_t)level;
    uint8_t odd = (uint8_t)(~GAME_VAR(uint8_t, 0xa54e5c) ^ word) & 1;
    int32_t shift = odd ? -(level / 4) : level / 4;

    uint8_t *obj = FIELD(uint8_t *, self, 0x20);
    uint8_t ty = FIELD(uint8_t, obj, 0x24) & 0x3e;
    uint32_t anim = FIELD(int32_t, obj, 0x48) >= 0x80 ? (uint32_t)(uintptr_t)(obj + 0x54)
                                                     : GAME_VAR(uint32_t, 0x5f2fd4);
    uint32_t id = (uint32_t)(FIELD(int32_t, obj, 0x40) / 128) * 90u;
    uint32_t image = ty == 0x16 ? CALL_THIS(0x41f130, anim, id) : CALL_THIS(0x41f2e0, anim, id);

    uint32_t vtable = FIELD(uint32_t, param_2, 0);
    uint32_t y = FIELD(uint32_t, self, 0x1c) - (uint32_t)(half_b / 2) + (uint32_t)shift;
    uint32_t x = FIELD(uint32_t, self, 0x18) - (uint32_t)(half_a / 2);

    return CALL_THIS(FIELD(uint32_t, vtable, 0x18), param_2, image, x, y, alpha, 0u, 0u, 0u);
}
