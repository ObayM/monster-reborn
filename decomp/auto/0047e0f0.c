#include "../decomp.h"

/* computes a position from a packed value plus half the size returned by a vtable method, then passes it to the object at Pointer_Object */
GAME_FN(0x47e0f0, THISCALL, uint32_t, CardAlbum_PointAtButton, (uint8_t *self, uint32_t idx)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *packed_table = FIELD(uint8_t *, self, 0x384);
    int32_t packed = FIELD(int32_t, packed_table, idx * 8 + 4);

    uint8_t *objA = FIELD(uint8_t *, self, 0x3cc);
    uint32_t *arg_slot = (uint32_t *)(frame + 0x14);
    *arg_slot = idx;
    CALL_THIS(FIELD(uint32_t *, objA, 0)[0], objA, arg_slot);

    uint32_t index = *arg_slot;
    uint8_t *base = self + 0x37c;
    CALL_THIS(FIELD(uint32_t *, base, 0)[2], base, index, 0xffffffffu);

    uint8_t *arr = FIELD(uint8_t *, base, 0x28);
    FIELD(uint32_t, arr, index * 4) = 0;

    uint8_t *objB = FIELD(uint8_t *, FIELD(uint8_t *, base, 0x60), index * 8 + 4);
    CALL_THIS(FIELD(uint32_t *, objB, 0)[0x38 / 4], objB,
              (uint32_t *)(frame + 0x8), (uint32_t *)(frame + 0xc));

    int32_t a = FIELD(int32_t, frame, 0x8);
    int32_t b = FIELD(int32_t, frame, 0xc);
    int32_t x = packed / 1000 + a / 2;
    int32_t y = packed % 1000 + b / 2;

    uint32_t edx_arg = (b < 0) ? 0xffffffffu : 0u;
    return CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, edx_arg,
                     (uint32_t)x, (uint32_t)y);
}
