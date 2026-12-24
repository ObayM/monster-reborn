#include "../decomp.h"

static uint32_t Frd32(uint32_t a) { return *(const uint32_t *)a; }
static void Fwr32(uint32_t a, uint32_t v) { *(uint32_t *)a = v; }
static void Fwr8(uint32_t a, uint8_t v) { *(uint8_t *)a = v; }

/* Constructor: initializes the object, shared references, global file objects and strings. */
GAME_FN(0x441210, THISCALL, uint32_t, Ctor_441210, (uint32_t self, uint32_t arg))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t tmp[4] = {0};
    uint32_t buf1;
    uint32_t edi, ebp, obj, vtbl, fn, ret, old, len;

    buf1 = (uint32_t)(frame + 0x1c);

    CALL_THIS(0x45cf80, self, 1);

    Fwr32(self + 0x00, 0x5dac44);
    Fwr32(self + 0x10, 0);
    Fwr8(self + 0x18, 0);
    Fwr8(self + 0x19, 0);
    Fwr32(self + 0x0c, 0x700);
    Fwr32(self + 0x14, 0x100);

    Fwr8(self + 0x34, (uint8_t)arg);
    CALL_THIS(0x402850, self + 0x34, 0);

    edi = self + 0x48;
    Fwr32(edi, 0x5da8dc);
    ebp = edi + 4;
    CALL_THIS(0x41cc60, ebp, 0, 0);
    Fwr32(edi, 0x5da8b4);

    obj = GAME_VAR(uint32_t, 0x5f33d4);
    vtbl = Frd32(obj);
    fn = Frd32(vtbl + 4);
    ret = CALL_THIS(fn, obj, buf1);
    CALL_THIS(0x4433f0, ebp, ret);
    CALL_THIS(0x41cc90, buf1);

    CALL_THIS(0x41ae80, self + 0x5c);
    Fwr32(self, 0x5dad30);
    CALL_THIS(0x487e70, self, arg, 0);

    Fwr32(self + 0xe8, 0x5da888);

    old = GAME_VAR(uint32_t, 0x5f2ff0);
    GAME_VAR(uint32_t, 0x5f2ff0) = old + 1;

    if (old == 0) {
        edi = CALL_CDECL(0x54a1d0, 0x8c);
        if (edi != 0) {
            CALL_THIS(0x413890, edi);
            CALL_THIS(0x486050, edi + 0x7c, (uint32_t)(frame + 0x3c));
            Fwr32(edi, 0x5da45c);
        } else {
            edi = 0;
        }
        GAME_VAR(uint32_t, 0x5f2ff8) = edi;

        edi = CALL_CDECL(0x54a1d0, 0x8c);
        if (edi != 0) {
            CALL_THIS(0x413890, edi);
            CALL_THIS(0x486050, edi + 0x7c, (uint32_t)(frame + 0x12));
            Fwr32(edi, 0x5da45c);
        } else {
            edi = 0;
        }
        GAME_VAR(uint32_t, 0x5f2ff4) = edi;

        Fwr8((uint32_t)tmp, (uint8_t)arg);
        CALL_THIS(0x402850, (uint32_t)tmp, 0);

        len = 0;
        while (*((const uint8_t *)(0x5eb89c + len)) != 0) {
            len++;
        }
        CALL_THIS(0x412b10, (uint32_t)tmp, 0x5eb89c, len);

        obj = GAME_VAR(uint32_t, 0x5f2ff8);
        vtbl = Frd32(obj);
        fn = Frd32(vtbl);
        CALL_THIS(fn, obj, tmp[0], tmp[1], tmp[2], tmp[3]);

        CALL_THIS(0x40e960, (uint32_t)tmp, 0x5eb884, (uint32_t)(frame + 0x13));

        obj = GAME_VAR(uint32_t, 0x5f2ff4);
        vtbl = Frd32(obj);
        fn = Frd32(vtbl);
        CALL_THIS(fn, obj, tmp[0], tmp[1], tmp[2], tmp[3]);

        obj = CALL_THIS(0x417f40, GAME_VAR(uint32_t, 0x5f2ff8), 0);
        vtbl = Frd32(obj);
        fn = Frd32(vtbl + 0x38);
        CALL_THIS(fn, obj, 0x5f2ffc, 0x5f3000);

        obj = CALL_THIS(0x417f40, GAME_VAR(uint32_t, 0x5f2ff4), 0);
        vtbl = Frd32(obj);
        fn = Frd32(vtbl + 0x38);
        CALL_THIS(fn, obj, 0x5f3004, 0x5f3008);
    }

    ret = Frd32(self + 0x30) + 0x28;
    obj = Frd32(self + 0x2c);
    Fwr32(self, 0x5dae50);
    CALL_THIS(0x488140, self, obj, ret);

    return self;
}
