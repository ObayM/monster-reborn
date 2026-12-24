#include "../decomp.h"

static int32_t sar32_4538f0(int32_t x, int n) {
    uint32_t u = (uint32_t)x;
    if (x < 0)
        return (int32_t)((u >> n) | (0xFFFFFFFFu << (32 - n)));
    return (int32_t)(u >> n);
}

static int32_t divPow2_4538f0(int32_t x, int n, uint32_t mask) {
    uint32_t adj = (x < 0) ? mask : 0u;
    return sar32_4538f0((int32_t)((uint32_t)x + adj), n);
}

/* computes adjusted coordinates and dispatches a virtual draw call on param_2 */
GAME_FN(0x4538f0, THISCALL, uint32_t, sub_4538f0, (uint8_t *self, uint32_t param_2)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    int32_t ga = GAME_VAR(int32_t, 0x5f2ffc);
    int32_t gb = GAME_VAR(int32_t, 0x5f3000);
    int32_t half_a = divPow2_4538f0(ga, 1, 1u);
    int32_t half_b = divPow2_4538f0(gb, 1, 1u);

    uint32_t field_obj = FIELD(uint32_t, self, 0x20);
    uint32_t get_ret = CALL_THIS(0x418b50, field_obj, (uint16_t *)(frame + 0x10));
    uint16_t word = *(uint16_t *)get_ret;

    uint32_t self10 = FIELD(uint32_t, self, 0x10);
    *(uint32_t *)(frame + 0x14) = 0xffu - self10;

    uint8_t cl = (uint8_t)(~GAME_VAR(uint8_t, 0xa54e5c));
    cl ^= (uint8_t)word;

    int32_t q4 = divPow2_4538f0((int32_t)self10, 2, 3u);
    uint32_t shift = (cl & 1u) ? (0u - (uint32_t)q4) : (uint32_t)q4;
    *(uint32_t *)(frame + 0x10) = shift;

    uint8_t *obj = (uint8_t *)FIELD(uint32_t, self, 0x20);
    uint8_t ty = *(uint8_t *)(obj + 0x24) & 0x3e;
    uint32_t f48 = *(uint32_t *)(obj + 0x48);

    uint32_t result;
    if (ty == 0x16) {
        uint32_t ecx_arg = ((int32_t)f48 >= 0x80) ? (uint32_t)(obj + 0x54)
                                                  : GAME_VAR(uint32_t, 0x5f2fd4);
        int32_t f40 = *(int32_t *)(obj + 0x40);
        uint32_t id = (uint32_t)divPow2_4538f0(f40, 7, 0x7fu) * 90u;
        result = CALL_THIS(0x41f130, ecx_arg, id);
    } else {
        uint32_t ecx_arg = ((int32_t)f48 >= 0x80) ? (uint32_t)(obj + 0x54)
                                                  : GAME_VAR(uint32_t, 0x5f2fd4);
        int32_t f40 = *(int32_t *)(obj + 0x40);
        uint32_t id = (uint32_t)divPow2_4538f0(f40, 7, 0x7fu) * 90u;
        result = CALL_THIS(0x41f2e0, ecx_arg, id);
    }

    uint32_t this2 = *(uint32_t *)(frame + 0x1c);
    uint32_t slot14 = *(uint32_t *)(frame + 0x14);
    uint32_t vtable = *(uint32_t *)this2;

    *(uint32_t *)(frame + 0x1c) = vtable;

    uint32_t shift_read = *(uint32_t *)(frame + 0x10);

    uint32_t half_b_div2 = (uint32_t)divPow2_4538f0(half_b, 1, 1u);
    uint32_t ycoord = FIELD(uint32_t, self, 0x1c) - half_b_div2 + shift_read;

    uint32_t half_a_div2 = (uint32_t)divPow2_4538f0(half_a, 1, 1u);
    uint32_t xcoord = FIELD(uint32_t, self, 0x18) - half_a_div2;

    uint32_t vt = *(uint32_t *)(frame + 0x1c);
    uint32_t fn = *(uint32_t *)((uint8_t *)vt + 0x18);

    return CALL_THIS(fn, this2, result, xcoord, ycoord, slot14, 0u, 0u, 0u);
}
