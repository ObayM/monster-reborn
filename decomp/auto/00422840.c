#include "../decomp.h"

static int32_t Asr16_422840(uint32_t v) {
    return (v & 0x80000000u) ? (int32_t)((v >> 16) | 0xffff0000u) : (int32_t)(v >> 16);
}

static int32_t RotSub16_422840(int32_t a, int32_t b, int32_t c, int32_t d) {
    uint32_t v = (uint32_t)a * (uint32_t)b - (uint32_t)c * (uint32_t)d;
    return Asr16_422840(v);
}

static int32_t RotAdd16_422840(int32_t a, int32_t b, int32_t c, int32_t d) {
    uint32_t v = (uint32_t)a * (uint32_t)b + (uint32_t)c * (uint32_t)d;
    return Asr16_422840(v);
}

static void Frame_Write32_422840(uint8_t *frame, uint32_t off, int32_t value) {
    *(volatile int32_t *)(frame + off) = value;
}

static int32_t Frame_Read32_422840(uint8_t *frame, uint32_t off) {
    return *(volatile int32_t *)(frame + off);
}

/* draws a rotated, scaled sprite and submits the resulting quad to Surface_DrawPolygon */
GAME_FN(0x422840, CDECLCALL, uint32_t, Sprite_DrawRotScaled, (uint32_t ctx, uint32_t *obj, int32_t x, int32_t y, uint32_t angle, int32_t sx, int32_t sy, uint32_t extra)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t vtable;
    uint32_t vfn;
    uint32_t muldiv;
    int32_t w, h;
    int32_t half_w, half_h, nw, nh, w2, h2;
    int32_t cs, sn;
    int32_t f6, f7, f8, f9, f8m1, f9m1;
    int32_t p;

    vtable = *(volatile uint32_t *)obj;
    vfn = *(volatile uint32_t *)(vtable + 0x38);
    CALL_THIS(vfn, obj, (uint32_t)(uintptr_t)(frame + 0x10), (uint32_t)(uintptr_t)(frame + 0x14));

    if (sx == 0 || sy == 0)
        return 0;

    muldiv = IMPORT(MulDiv);
    w = (int32_t)CALL_STD(muldiv, (uint32_t)Frame_Read32_422840(frame, 0x10) - 1u, (uint32_t)sx, 0x10000u);
    h = (int32_t)CALL_STD(muldiv, (uint32_t)Frame_Read32_422840(frame, 0x14) - 1u, (uint32_t)sy, 0x10000u);
    Frame_Write32_422840(frame, 0x70, h);

    if (w == 0 || h == 0)
        return 0;

    f6 = *(volatile int32_t *)((uint8_t *)obj + 0x18);
    f8 = *(volatile int32_t *)((uint8_t *)obj + 0x20);
    f7 = *(volatile int32_t *)((uint8_t *)obj + 0x1c);
    f9 = *(volatile int32_t *)((uint8_t *)obj + 0x24);

    Frame_Write32_422840(frame, 0x38, f6);
    Frame_Write32_422840(frame, 0x50, f6);

    f8m1 = (int32_t)((uint32_t)f8 - 1u);
    Frame_Write32_422840(frame, 0x40, f8m1);
    Frame_Write32_422840(frame, 0x48, f8m1);

    cs = GAME_VAR(int32_t, ADDR(Math_Cosines) + ((angle & 0x1ffu) << 2));
    Frame_Write32_422840(frame, 0x3c, f7);

    sn = GAME_VAR(int32_t, ADDR(Math_Cosines) + (((angle - 0x80u) & 0x1ffu) << 2));
    Frame_Write32_422840(frame, 0x44, f7);

    f9m1 = (int32_t)((uint32_t)f9 - 1u);
    Frame_Write32_422840(frame, 0x4c, f9m1);
    Frame_Write32_422840(frame, 0x54, f9m1);

    half_w = w / 2;
    half_h = h / 2;
    nw = -half_w;
    nh = -half_h;
    w2 = (int32_t)((uint32_t)w + 1u) / 2;
    h2 = (int32_t)((uint32_t)h + 1u) / 2;

    p = (int32_t)((uint32_t)RotSub16_422840(nw, cs, nh, sn) + (uint32_t)x);
    Frame_Write32_422840(frame, 0x18, p);
    p = (int32_t)((uint32_t)RotAdd16_422840(nh, cs, nw, sn) + (uint32_t)y);
    Frame_Write32_422840(frame, 0x1c, p);

    p = (int32_t)((uint32_t)RotSub16_422840(w2, cs, nh, sn) + (uint32_t)x);
    Frame_Write32_422840(frame, 0x20, p);
    p = (int32_t)((uint32_t)RotAdd16_422840(nh, cs, w2, sn) + (uint32_t)y);
    Frame_Write32_422840(frame, 0x24, p);

    p = (int32_t)((uint32_t)RotSub16_422840(w2, cs, h2, sn) + (uint32_t)x);
    Frame_Write32_422840(frame, 0x28, p);
    p = (int32_t)((uint32_t)RotAdd16_422840(h2, cs, w2, sn) + (uint32_t)y);
    Frame_Write32_422840(frame, 0x2c, p);

    p = (int32_t)((uint32_t)RotSub16_422840(nw, cs, h2, sn) + (uint32_t)x);
    Frame_Write32_422840(frame, 0x30, p);
    p = (int32_t)((uint32_t)RotAdd16_422840(h2, cs, nw, sn) + (uint32_t)y);
    Frame_Write32_422840(frame, 0x34, p);

    return CALL(Surface_DrawPolygon, ctx,
                     (uint32_t)(uintptr_t)obj,
                     (uint32_t)(uintptr_t)(frame + 0x38),
                     (uint32_t)(uintptr_t)(frame + 0x18),
                     extra, 0u, 4u);
}
