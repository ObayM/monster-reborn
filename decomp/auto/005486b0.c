#include "../decomp.h"

/* initializes/loads the resource set for the current state index into the object */
typedef struct LoadParams LoadParams;
struct LoadParams {
    uint32_t size;    /* 0x00 */
    uint32_t stride;  /* 0x04 */
    uint32_t mode;    /* 0x08 */
    uint32_t flags;   /* 0x0c */
    uint32_t out0;    /* 0x10 */
    uint32_t out1;    /* 0x14 */
};
_Static_assert(offsetof(LoadParams, size) == 0x00 &&
               offsetof(LoadParams, stride) == 0x04 &&
               offsetof(LoadParams, mode) == 0x08 &&
               offsetof(LoadParams, flags) == 0x0c &&
               offsetof(LoadParams, out0) == 0x10 &&
               offsetof(LoadParams, out1) == 0x14, "LoadParams");

static uint32_t VTableGet(uint32_t obj, uint32_t off) {
    return *(uint32_t *)(*(uint32_t *)(uintptr_t)obj + off);
}

GAME_FN(0x5486b0, THISCALL, uint32_t, DirectPad_Open, (uint8_t *self)) {
    uint32_t local_out;
    LoadParams sp;
    uint32_t i;

    CALL(DirectPad_Release, self);
    FIELD(uint8_t, self, 0x20c) = 0;
    if (FIELD(uint32_t, self, 0x228) == 0x13)
        return 2;

    FIELD(uint32_t, self, 4) = 0;
    for (i = 0; i < 0x80; i++)
        ((uint32_t *)(self + 8))[i] = 0;

    if (Pad_DeviceCount == 0)
        return 2;

    local_out = 0;
    {
        uint32_t g = DirectInput_Object;
        uint32_t obj0 = *(uint32_t *)(g + 8);
        uint32_t idx, base, entry, r;

        if (obj0 == 0)
            return 2;

        idx = FIELD(uint32_t, self, 0x228);
        base = Pad_Devices;
        entry = base + (idx - 3u) * 20u;
        if (*(uint8_t *)(entry + 0x10) == 0) {
            FIELD(uint32_t, self, 0x228) = 0x13;
            return 2;
        }

        r = CALL_THIS(VTableGet(obj0, 0xc), obj0, obj0, entry, &local_out, 0);
        if ((int32_t)r < 0)
            return 2;
    }

    {
        uint32_t obj = local_out;
        uint32_t r = CALL_STD(VTableGet(obj, 0), obj, ADDR(Input_IidDinputDevice2), self + 0x22c);
        CALL_STD(VTableGet(obj, 8), obj);
        if ((int32_t)r < 0)
            return 2;
    }

    {
        uint32_t o = FIELD(uint32_t, self, 0x22c);
        FIELD(uint32_t, self, 0x230) = 0x244;
        CALL_THIS(VTableGet(o, 0x3c), o, o, self + 0x230);

        o = FIELD(uint32_t, self, 0x22c);
        FIELD(uint32_t, self, 0x474) = 0x2c;
        CALL_THIS(VTableGet(o, 0xc), o, o, self + 0x474);
    }

    {
        uint32_t o = FIELD(uint32_t, self, 0x22c);
        if (CALL_STD(VTableGet(o, 0x2c), o, ADDR(Data_DIJoyDataFormat)) != 0) {
            uint32_t chk = FIELD(uint32_t, self, 0x22c);
            if (chk != 0) {
                CALL_STD(VTableGet(chk, 8), chk);
                FIELD(uint32_t, self, 0x22c) = 0;
            }
            return 2;
        }
    }

    {
        uint32_t o = FIELD(uint32_t, self, 0x22c);
        uint32_t vt34 = VTableGet(o, 0x34);
        uint32_t v = CALL(WinApp_GetCurrentWindow, 6);
        uint32_t r = CALL_STD(vt34, o, v, 6);
        if (r != 0) {
            uint32_t chk = FIELD(uint32_t, self, 0x22c);
            if (chk != 0) {
                CALL_STD(VTableGet(chk, 8), chk);
                FIELD(uint32_t, self, 0x22c) = 0;
            }
        }
    }

    for (i = 0; i < 6; i++)
        ((uint32_t *)&sp)[i] = 0;
    sp.size = 0x18;
    sp.stride = 0x10;
    sp.mode = 0;
    sp.flags = 1;
    {
        uint32_t o = FIELD(uint32_t, self, 0x22c);
        CALL_STD(VTableGet(o, 0x14), o, 4, &sp);
    }
    {
        uint32_t f4 = sp.out0;
        uint32_t f5 = sp.out1;
        int32_t v1 = (int32_t)(f5 + f4 * 2u);
        int32_t v2 = (int32_t)(f4 + f5 * 2u);
        FIELD(uint32_t, self, 0x218) = (uint32_t)(v1 / 3);
        FIELD(uint32_t, self, 0x21c) = (uint32_t)(v2 / 3);
    }

    for (i = 0; i < 6; i++)
        ((uint32_t *)&sp)[i] = 0;
    sp.size = 0x18;
    sp.stride = 0x10;
    sp.mode = 4;
    sp.flags = 1;
    {
        uint32_t o = FIELD(uint32_t, self, 0x22c);
        CALL_STD(VTableGet(o, 0x14), o, 4, &sp);
    }
    {
        uint32_t o7 = FIELD(uint32_t, self, 0x22c);
        uint32_t f4 = sp.out0;
        uint32_t f5 = sp.out1;
        int32_t w1 = (int32_t)(f5 + f4 * 2u);
        int32_t w2 = (int32_t)(f4 + f5 * 2u);
        FIELD(uint8_t, self, 0x20c) = 1;
        FIELD(uint32_t, self, 0x220) = (uint32_t)(w1 / 3);
        FIELD(uint8_t, self, 0x4a0) = 0;
        FIELD(uint32_t, self, 0x224) = (uint32_t)(w2 / 3);
        if (CALL_STD(VTableGet(o7, 0x1c), o7) != 0)
            FIELD(uint8_t, self, 0x4a0) = 0;
        else
            FIELD(uint8_t, self, 0x4a0) = 1;
    }
    return 0;
}
