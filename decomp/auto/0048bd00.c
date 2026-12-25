#include "../decomp.h"

/* Builds three sub-rectangles and invokes an interface method with thousandths timing values. */
static uint8_t bd_rd8(uint32_t addr, uint32_t off) {
    return FIELD(uint8_t, (void *)(uintptr_t)addr, off);
}

static uint32_t bd_rd32(uint32_t addr, uint32_t off) {
    return FIELD(uint32_t, (void *)(uintptr_t)addr, off);
}

static void bd_wr32(uint32_t addr, uint32_t off, uint32_t val) {
    FIELD(uint32_t, (void *)(uintptr_t)addr, off) = val;
}

GAME_FN(0x48bd00, THISCALL, uint32_t, VolumeSlider_Draw, (uint32_t self, uint32_t arg)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    if (bd_rd8(self, 0x3c) == 0) {
        return 0;
    }

    uint32_t edi = bd_rd32(self, 0x64);
    uint32_t c28 = bd_rd32(self, 0x28);
    uint32_t v54 = bd_rd32(bd_rd32(edi, 8), 0x54);
    FIELD(uint32_t, frame, 0x10) = v54;

    if (c28 == 0xffffffffu || bd_rd32(self, 0x24) == 0xffffffffu) {
        FIELD(uint32_t, frame, 0x2c) = 10;
        FIELD(uint32_t, frame, 0x18) = 0;
        FIELD(uint32_t, frame, 0x1c) = 0;
        uint32_t x = bd_rd32(self, 0x44);
        FIELD(uint32_t, frame, 0x20) = x;
        FIELD(uint32_t, frame, 0x24) = x;

        uint32_t obj1 = bd_rd32(edi, 0x50);
        uint32_t vtbl1 = bd_rd32(obj1, 0);
        CALL_THIS(bd_rd32(vtbl1, 0), obj1, (uint32_t)(uintptr_t)(frame + 0x2c));

        uint32_t handle = FIELD(uint32_t, frame, 0x2c);
        uint32_t ediVtbl = bd_rd32(edi, 0);
        CALL_THIS(bd_rd32(ediVtbl, 8), edi, handle, 0xffffffffu);

        uint32_t handle2 = FIELD(uint32_t, frame, 0x2c);
        bd_wr32(bd_rd32(edi, 0x28), handle2 * 4u, 0);

        uint32_t vtblArg = bd_rd32(arg, 0);
        FIELD(uint32_t, frame, 0x14) = vtblArg;

        int32_t sv = (int32_t)v54;
        int32_t q = sv / 1000;
        int32_t r = sv % 1000;

        uint32_t firstVal = bd_rd32(bd_rd32(edi, 0x60), handle2 * 8u + 4u);
        CALL_THIS(bd_rd32(vtblArg, 0x4c), arg, firstVal, (uint32_t)q, (uint32_t)r,
                  (uint32_t)(uintptr_t)(frame + 0x18), 0, 0);
    }

    edi = bd_rd32(self, 0x64);
    uint32_t v5c = bd_rd32(bd_rd32(edi, 8), 0x5c);
    uint32_t c28b = bd_rd32(self, 0x28);
    FIELD(uint32_t, frame, 0x10) = v5c;

    if (c28b == 1u || bd_rd32(self, 0x24) == 1u) {
        uint32_t x = bd_rd32(self, 0x44);
        FIELD(uint32_t, frame, 0x1c) = 0;
        FIELD(uint32_t, frame, 0x18) = x;
        FIELD(uint32_t, frame, 0x24) = x;
        FIELD(uint32_t, frame, 0x2c) = 10;
        FIELD(uint32_t, frame, 0x20) = x * 2u;

        uint32_t obj1 = bd_rd32(edi, 0x50);
        uint32_t vtbl1 = bd_rd32(obj1, 0);
        CALL_THIS(bd_rd32(vtbl1, 0), obj1, (uint32_t)(uintptr_t)(frame + 0x2c));

        uint32_t handle = FIELD(uint32_t, frame, 0x2c);
        uint32_t ediVtbl = bd_rd32(edi, 0);
        CALL_THIS(bd_rd32(ediVtbl, 8), edi, handle, 0xffffffffu);

        uint32_t handle2 = FIELD(uint32_t, frame, 0x2c);
        bd_wr32(bd_rd32(edi, 0x28), handle2 * 4u, 0);

        uint32_t vtblArg = bd_rd32(arg, 0);
        FIELD(uint32_t, frame, 0x14) = vtblArg;

        int32_t sv = (int32_t)v5c;
        int32_t q = sv / 1000;
        int32_t r = sv % 1000;

        uint32_t firstVal = bd_rd32(bd_rd32(edi, 0x60), handle2 * 8u + 4u);
        CALL_THIS(bd_rd32(vtblArg, 0x4c), arg, firstVal, (uint32_t)q, (uint32_t)r,
                  (uint32_t)(uintptr_t)(frame + 0x18), 0, 0);
    }

    edi = bd_rd32(self, 0x64);
    uint32_t x = bd_rd32(self, 0x44);
    uint32_t v54b = bd_rd32(bd_rd32(edi, 8), 0x54);
    FIELD(uint32_t, frame, 0x10) = v54b;

    uint32_t y = bd_rd32(self, 0x48);
    FIELD(uint32_t, frame, 0x24) = x;
    uint32_t c2c = bd_rd32(self, 0x2c);
    uint32_t x2 = x * 2u;
    FIELD(uint32_t, frame, 0x18) = x2;
    uint32_t right = x2 + y;
    FIELD(uint32_t, frame, 0x1c) = 0;
    FIELD(uint32_t, frame, 0x20) = right;

    if (c2c == 3u) {
        FIELD(uint32_t, frame, 0x14) = bd_rd32(self, 0x30);
    } else {
        uint32_t p58 = bd_rd32(self, 0x58);
        uint32_t h = bd_rd32(self, 0x5c) - p58;
        uint32_t dv = bd_rd32(self, 0x54) - p58;
        uint32_t dx = bd_rd32(self, 0x4c) - y;
        uint32_t prod = dv * dx;
        uint32_t half = (uint32_t)((int32_t)h / 2);
        uint32_t numer = half + prod;
        uint32_t res = (uint32_t)((int32_t)numer / (int32_t)h);
        FIELD(uint32_t, frame, 0x14) = res;
    }

    uint32_t obj1 = bd_rd32(edi, 0x50);
    FIELD(uint32_t, frame, 0x2c) = 10;
    uint32_t vtbl1 = bd_rd32(obj1, 0);
    CALL_THIS(bd_rd32(vtbl1, 0), obj1, (uint32_t)(uintptr_t)(frame + 0x2c));

    uint32_t handle = FIELD(uint32_t, frame, 0x2c);
    uint32_t ediVtbl = bd_rd32(edi, 0);
    CALL_THIS(bd_rd32(ediVtbl, 8), edi, handle, 0xffffffffu);

    uint32_t handle2 = FIELD(uint32_t, frame, 0x2c);
    uint32_t val = FIELD(uint32_t, frame, 0x10);
    bd_wr32(bd_rd32(edi, 0x28), handle2 * 4u, 0);

    uint32_t vtblArg = bd_rd32(arg, 0);
    int32_t sv = (int32_t)val;
    int32_t q = sv / 1000;
    int32_t r = sv % 1000;

    uint32_t freshX = bd_rd32(self, 0x44);
    uint32_t extra = FIELD(uint32_t, frame, 0x14);
    uint32_t arg2 = (uint32_t)q + freshX + extra;
    uint32_t firstVal = bd_rd32(bd_rd32(edi, 0x60), handle2 * 8u + 4u);

    CALL_THIS(bd_rd32(vtblArg, 0x4c), arg, firstVal, arg2, (uint32_t)r,
              (uint32_t)(uintptr_t)(frame + 0x18), 0, 0);

    return 0;
}
