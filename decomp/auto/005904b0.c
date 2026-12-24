#include "../decomp.h"

typedef struct {
    uint16_t value;      /* 0x00 */
    uint8_t flag;        /* 0x02 */
    uint8_t pad_03;      /* 0x03 */
    uint8_t flags;       /* 0x04 */
} StateObj_5904b0;
_Static_assert(offsetof(StateObj_5904b0, value) == 0 && offsetof(StateObj_5904b0, flag) == 2 &&
               offsetof(StateObj_5904b0, flags) == 4, "StateObj_5904b0");

/* dispatches on a global state byte, updates game globals, and returns the next state */
GAME_FN(0x5904b0, CDECLCALL, uint16_t, sub_5904b0, (StateObj_5904b0 *self)) {
    if ((self->flags & 4) != 0) {
        return 0;
    }

    switch (GAME_VAR(uint8_t, 0xa55c8a)) {
    case 0x7a:
        CALL_CDECL(0x5747e0,
                   (uint32_t)(self->flag & 1),
                   (uint32_t)self->value,
                   ((uint32_t)GAME_VAR(uint8_t, 0xa55c8b) << 8) | (uint32_t)(self->flag & 1),
                   0xc);
        return 0x78;

    case 0x7b:
    case 0x7c: {
        uint8_t b;
        uint32_t p;
        b = (uint8_t)CALL_CDECL(0x56a030, (uint32_t)(self->flag & 1));
        GAME_VAR(uint8_t, 0xa55c8b) = b;
        uint32_t side = self->flag & 1;
        p = CALL_CDECL(0x40cab0);
        CALL_CDECL(0x5adb10, (uint32_t)(self->flag & 1), p, 1, 0, 0xc, side);
        return 0x7a;
    }

    case 0x7d: {
        uint32_t v;
        v = CALL_CDECL(0x4022e0, (uint32_t)self->value);
        CALL_CDECL(0x40c940, (uint32_t)(self->flag & 1), 6, v & 0xffff, 0);
        return 0x7c;
    }

    case 0x80:
        if (CALL_CDECL(0x570b40, (uint32_t)(self->flag & 1)) != 0) {
            if (CALL_CDECL(0x56a000, (uint32_t)(self->flag & 1)) != 0) {
                uint32_t v;
                uint32_t r;
                v = CALL_CDECL(0x4022e0, (uint32_t)self->value);
                r = CALL_CDECL(0x599e30, (uint32_t)(self->flag & 1), v, 0);
                if (r != 0) {
                    uint32_t f;
                    uint32_t g;
                    f = (uint32_t)(self->flag & 1);
                    g = GAME_VAR(uint32_t, 0xa54e5c);
                    if (((((g >> 1) & 3) >> f) & 1) != 0) {
                        CALL_CDECL(0x5af5a0,
                                   (uint32_t)(self->flag & 1),
                                   (uint32_t)self->value,
                                   0);
                        return 0x7c;
                    }
                    CALL_CDECL(0x5bf800, 0x1a);
                    return 0x7d;
                }
            }
        }
        break;

    default:
        break;
    }

    return 0;
}
