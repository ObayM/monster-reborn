#include "../decomp.h"

/* Updates one entry of a 6-slot table and dispatches its draw through one of two paths */
GAME_FN(0x4531c0, THISCALL, uint32_t, DisableEffect_Draw, (uint8_t *self, uint32_t ctx)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *slot10 = (uint32_t *)(frame + 0x10);
    uint32_t *slot14 = (uint32_t *)(frame + 0x14);
    uint32_t *slot18 = (uint32_t *)(frame + 0x18);

    uint16_t flags = FIELD(uint16_t, self, 0x14);
    uint64_t r = CALL64(Place_GetScreenPos,
                              (uint32_t)(flags & 1),
                              (uint32_t)((flags >> 1) & 0x1f),
                              (uint32_t)((flags >> 6) & 0xff));
    uint32_t low = (uint32_t)r;
    uint32_t high = (uint32_t)(r >> 32);

    int32_t pos = FIELD(int32_t, self, 0x10);
    uint32_t remainder = (uint32_t)((pos / 2) % 6);

    uint32_t objA = FIELD(uint32_t, self, 0x68);
    *slot10 = remainder;
    uint32_t vtblA = *(uint32_t *)(uintptr_t)objA;
    CALL_THIS(*(uint32_t *)(uintptr_t)vtblA, (void *)(uintptr_t)objA, slot10);

    uint32_t idxForObj18 = *slot10;
    uint32_t obj18 = (uint32_t)(uintptr_t)(self + 0x18);
    uint32_t vtbl18 = *(uint32_t *)(uintptr_t)obj18;
    CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl18 + 8),
              (void *)(uintptr_t)obj18, idxForObj18, 0xffffffffu);

    uint32_t arrayBase = FIELD(uint32_t, self, 0x40);
    uint32_t idxForArray = *slot10;
    *(uint32_t *)(uintptr_t)(arrayBase + idxForArray * 4u) = 0;

    uint32_t entryBase = FIELD(uint32_t, self, 0x78);
    uint32_t idxForEntry = *slot10;
    uint32_t objB = *(uint32_t *)(uintptr_t)(entryBase + idxForEntry * 8u + 4u);

    uint32_t vtblB = *(uint32_t *)(uintptr_t)objB;
    CALL_THIS(*(uint32_t *)(uintptr_t)(vtblB + 0x38),
              (void *)(uintptr_t)objB, slot18, slot14);

    if (FIELD(uint8_t, self, 0x15) & 0x40) {
        int32_t out18 = (int32_t)*slot18;
        int32_t out14 = (int32_t)*slot14;
        uint32_t x = low - (uint32_t)(out14 / 2);
        uint32_t y = high - (uint32_t)(out18 / 2);
        return CALL(Sprite_DrawTurned, ctx, objB, x, y, 0x5a, 0x10000);
    } else {
        int32_t out14 = (int32_t)*slot14;
        int32_t out18 = (int32_t)*slot18;
        uint32_t x = low - (uint32_t)(out18 / 2);
        uint32_t y = high - (uint32_t)(out14 / 2);
        uint32_t vtblC = *(uint32_t *)(uintptr_t)ctx;
        return CALL_THIS(*(uint32_t *)(uintptr_t)(vtblC + 0x4c),
                         (void *)(uintptr_t)ctx,
                         (void *)(uintptr_t)objB,
                         x, y, 0u, 0u, 0u);
    }
}
