#include "../decomp.h"

/* produces two size outputs from one of three sources (cached size, COM-style getters, or a thiscall interface) */
GAME_FN(0x546720, THISCALL, uint32_t, GetSizeHimetric_546720, (uint8_t *self, uint32_t *out1, uint32_t *out2)) {
    uint32_t p = FIELD(uint32_t, self, 0x08);
    if (p != 0) {
        *out1 = FIELD(uint32_t, (void *)p, 0x04);
        p = FIELD(uint32_t, self, 0x08);
        *out2 = FIELD(uint32_t, (void *)p, 0x08);
        return 0;
    }
    p = FIELD(uint32_t, self, 0x10);
    if (p != 0) {
        uint32_t obj = p;
        uint32_t vtbl;
        uint32_t fn;
        uint32_t hdc;
        uint32_t dpi;
        uint32_t v;
        vtbl = FIELD(uint32_t, (void *)obj, 0x00);
        fn = FIELD(uint32_t, (void *)vtbl, 0x18);
        CALL_STD(fn, obj, (uint32_t)out1);
        obj = FIELD(uint32_t, self, 0x10);
        vtbl = FIELD(uint32_t, (void *)obj, 0x00);
        fn = FIELD(uint32_t, (void *)vtbl, 0x1c);
        CALL_STD(fn, obj, (uint32_t)out2);
        hdc = CALL_STD(GAME_VAR(uint32_t, 0x5da274), 0);
        dpi = CALL_STD(GAME_VAR(uint32_t, 0x5da034), hdc, 0x58);
        v = *out1;
        *out1 = CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), v, dpi, 0x9ec);
        dpi = CALL_STD(GAME_VAR(uint32_t, 0x5da034), hdc, 0x5a);
        v = *out2;
        *out2 = CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), v, dpi, 0x9ec);
        CALL_STD(GAME_VAR(uint32_t, 0x5da270), 0, hdc);
        return 0;
    }
    p = FIELD(uint32_t, self, 0x14);
    if (p != 0) {
        uint8_t *frame = (uint8_t *)guest_frame();
        uint32_t obj = FIELD(uint32_t, self, 0x24);
        uint32_t vtbl;
        uint32_t r;
        FIELD(uint32_t, frame, 0x08) = obj;
        vtbl = FIELD(uint32_t, (void *)obj, 0x00);
        r = CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0x30), obj, 1, (uint32_t)(frame + 0x0c));
        vtbl = FIELD(uint32_t, (void *)obj, 0x00);
        r = CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0x2c), obj, r);
        CALL_STD(FIELD(uint32_t, self, 0x1c), r);
        *out1 = FIELD(uint32_t, frame, 0x14);
        *out2 = FIELD(uint32_t, frame, 0x18);
        return 0;
    }
    return 1;
}
