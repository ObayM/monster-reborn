#include "../decomp.h"

static int32_t Lookup_450ad0(uint32_t idx)
{
    return FIELD(int32_t, (uint8_t *)ADDR(Math_Cosines), idx * 4);
}

/* updates two shared-context entries and invokes a virtual method on the given object, using values from self */
GAME_FN(0x450ad0, THISCALL, uint32_t, ShowCardEffect_Draw, (uint8_t *self, uint8_t *arg))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t field10 = FIELD(int32_t, self, 0x10);
    int32_t scale;
    int32_t h;

    if (field10 < 0) {
        scale = Lookup_450ad0((uint32_t)field10 & 0x1ff) >> 9;
    } else {
        scale = 0x80;
    }
    if (field10 < 0x100) {
        h = (int32_t)((uint32_t)scale + (uint32_t)scale);
    } else {
        h = Lookup_450ad0(((uint32_t)field10 - 0x100) & 0x1ff) >> 8;
    }

    uint8_t *ctx = (uint8_t *)(uintptr_t)(uint32_t)CardArt_FullList;

    FIELD(uint32_t, frame, 0x10) = FIELD(uint32_t, self, 0x12c);
    {
        uint8_t *obj = (uint8_t *)(uintptr_t)FIELD(uint32_t, ctx, 0x50);
        uint8_t *vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, obj, 0x00);
        CALL_THIS(FIELD(uint32_t, vt, 0x00), obj, (uint32_t)(uintptr_t)(frame + 0x10));
    }
    uint32_t id1 = FIELD(uint32_t, frame, 0x10);
    {
        uint8_t *vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, ctx, 0x00);
        CALL_THIS(FIELD(uint32_t, vt, 0x08), ctx, id1, 0xffffffffu);
    }
    {
        uint8_t *arr28 = (uint8_t *)(uintptr_t)FIELD(uint32_t, ctx, 0x28);
        FIELD(uint32_t, arr28, id1 * 4) = 0;
    }
    {
        uint8_t *arr60 = (uint8_t *)(uintptr_t)FIELD(uint32_t, ctx, 0x60);
        uint8_t *obj = (uint8_t *)(uintptr_t)FIELD(uint32_t, arr60, id1 * 8 + 4);
        uint8_t *vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, obj, 0x00);
        CALL_THIS(FIELD(uint32_t, vt, 0x38), obj,
                  (uint32_t)(uintptr_t)(frame + 0x14),
                  (uint32_t)(uintptr_t)(frame + 0x18));
    }

    int32_t out1 = FIELD(int32_t, frame, 0x14);
    int32_t out2 = FIELD(int32_t, frame, 0x18);
    int32_t A = (int32_t)((uint32_t)out1 * (uint32_t)scale) >> 8;
    int32_t B = (int32_t)((uint32_t)out2 * (uint32_t)scale) >> 8;
    FIELD(int32_t, frame, 0x1c) = A;
    FIELD(int32_t, frame, 0x20) = B;

    ctx = (uint8_t *)(uintptr_t)(uint32_t)CardArt_FullList;
    FIELD(uint32_t, frame, 0x10) = FIELD(uint32_t, self, 0x12c);
    {
        uint8_t *obj = (uint8_t *)(uintptr_t)FIELD(uint32_t, ctx, 0x50);
        uint8_t *vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, obj, 0x00);
        CALL_THIS(FIELD(uint32_t, vt, 0x00), obj, (uint32_t)(uintptr_t)(frame + 0x10));
    }
    uint32_t id2 = FIELD(uint32_t, frame, 0x10);
    {
        uint8_t *vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, ctx, 0x00);
        CALL_THIS(FIELD(uint32_t, vt, 0x08), ctx, id2, 0xffffffffu);
    }
    {
        uint8_t *arr28 = (uint8_t *)(uintptr_t)FIELD(uint32_t, ctx, 0x28);
        FIELD(uint32_t, arr28, id2 * 4) = 0;
    }

    int32_t Aval = FIELD(int32_t, frame, 0x1c);
    int32_t Bval = FIELD(int32_t, frame, 0x20);
    int32_t x = (int32_t)((uint32_t)FIELD(int32_t, self, 0x14) - (uint32_t)(Aval / 2));
    int32_t y = (int32_t)((uint32_t)FIELD(int32_t, self, 0x18) - (uint32_t)(Bval / 2));
    uint8_t *vtArg = (uint8_t *)(uintptr_t)FIELD(uint32_t, arg, 0x00);
    {
        uint8_t *arr60 = (uint8_t *)(uintptr_t)FIELD(uint32_t, ctx, 0x60);
        uint8_t *objD = (uint8_t *)(uintptr_t)FIELD(uint32_t, arr60, id2 * 8 + 4);
        FIELD(uint32_t, frame, 0x28) = (uint32_t)(uintptr_t)vtArg;
        CALL_THIS(FIELD(uint32_t, vtArg, 0x48), arg,
                  (uint32_t)(uintptr_t)objD,
                  (uint32_t)x, (uint32_t)y, (uint32_t)h, 0,
                  (uint32_t)(uintptr_t)(frame + 0x1c), 0);
    }

    int32_t f10 = FIELD(int32_t, self, 0x10);
    if (f10 >= 0 && f10 <= 0x100) {
        return CALL(ActivateEffect_Draw, self, (uint32_t)(uintptr_t)arg);
    }
    return (uint32_t)f10;
}
