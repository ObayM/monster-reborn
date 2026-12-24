#include "../decomp.h"

typedef struct Obj4a4d60 {
    uint32_t f00; /* 0x00 */
    uint32_t f04; /* 0x04 */
    uint32_t f08; /* 0x08 */
    uint32_t f0c; /* 0x0c */
    uint32_t f10; /* 0x10 */
    uint32_t f14; /* 0x14 */
    uint32_t f18; /* 0x18 */
} Obj4a4d60;
_Static_assert(offsetof(Obj4a4d60, f04) == 4 &&
               offsetof(Obj4a4d60, f08) == 8 &&
               offsetof(Obj4a4d60, f18) == 0x18, "Obj4a4d60");

/* obtains data through a helper stream and returns a status code */
GAME_FN(0x4a4d60, THISCALL, uint32_t, sub_4a4d60_4a4d60,
        (Obj4a4d60 *self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    /* a0..a3 are a string object passed by value, destroyed here */
    uint32_t stream[12];
    uint32_t data, size;

    CALL_THIS(0x540e20, stream);
    CALL_THIS(0x543170, stream, STACK_ARGS(uint32_t, 0));

    uint32_t g = GAME_VAR(uint32_t, 0x5f6e00);
    uint32_t dev = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, g, 0), 0), g);
    int owned = dev != 0;
    uint32_t code = 0;

    if (CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dev, 0), 0), dev, stream) != 0) {
        code = 1;
    } else if (CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dev, 0), 4), dev, &data, &size) != 0) {
        code = 2;
    } else if (CALL_THIS(0x4a4c50, self, data, size, a4) != 0) {
        code = 3;
    }
    if (code == 0 &&
        !(a4 == 0x20 &&
          CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dev, 0), 0xc), dev, self->f04, self->f08 << 2) == 0)) {
        uint32_t r = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dev, 0), 8), dev, self->f18);
        if (owned) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dev, 0), 0x18), dev, 1);
        }
        CALL_THIS(0x540e80, stream);
        if (a1 != 0) {
            uint8_t *rc = (uint8_t *)(a1 - 1);
            uint8_t n = *rc;
            if (n == 0 || n == 0xff) {
                CALL_CDECL(0x54a2d0, a1 - 1);
            } else {
                *rc = (uint8_t)(n - 1);
            }
        }
        return r != 0 ? 4 : 0;
    }

    if (owned) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dev, 0), 0x18), dev, 1);
    }
    CALL_THIS(0x540e80, stream);
    CALL_THIS(0x402850, STACK_ARGS(uint32_t, 0), 1);
    return code;
}
