#include "../decomp.h"

typedef struct Obj584500 {
    uint16_t id;      /* 0x00 */
    uint16_t bits;    /* 0x02 */
    uint16_t flags;   /* 0x04 */
    uint16_t pad06;   /* 0x06 */
    uint16_t field08; /* 0x08 */
} Obj584500;
_Static_assert(offsetof(Obj584500, bits) == 2 && offsetof(Obj584500, flags) == 4 &&
               offsetof(Obj584500, field08) == 8, "Obj584500");

/* validates an object against its bitmask table and card data, posting an event on success */
GAME_FN(0x584500, CDECLCALL, uint32_t, sub_584500, (Obj584500 *obj)) {
    uint16_t w2 = obj->bits;
    uint32_t b = ((uint32_t)w2 >> 1) & 0x1f;
    uint32_t bit0 = (uint32_t)w2 & 1;
    uint32_t cell = *(uint32_t *)(0xa55d74u + b * 144u + bit0 * 3396u) & 0xfff;
    uint32_t slot;

    if ((uint16_t)cell != obj->id)
        return 0;

    slot = (uint32_t)(uintptr_t)obj;
    if (CALL_CDECL(0x583470, obj, 0, &slot) == 0) {
        FIELD(uint8_t, obj, 0x04) |= 8;
        return 0;
    }
    if (CALL_CDECL(0x57a470, obj, slot) == 0) {
        FIELD(uint8_t, obj, 0x04) |= 8;
        return 0;
    }

    uint32_t bitsres = CALL_CDECL(0x4025d0, (uint32_t)obj->id);
    if ((uint16_t)bitsres == 0x15) {
        uint16_t f = obj->flags;
        if (f & 4) {
            obj->flags = (uint16_t)(f | 8);
            return bitsres & 0xffff0000u;
        }
    }

    {
        uint16_t w2b = obj->bits;
        uint32_t b2 = ((uint32_t)w2b >> 1) & 0x1f;
        uint32_t l0 = (uint32_t)w2b & 1;
        (void)CALL_CDECL(0x574990, l0, (b2 << 8) | l0, slot);
    }

    {
        uint32_t id = CALL_CDECL(0x4022e0, (uint32_t)obj->id) & 0xffff;
        if (id != 0x3c2 && id != 0x5a8)
            return 0;
    }

    {
        uint16_t w2c = obj->bits;
        uint32_t a1 = ((uint32_t)w2c << 15) | 0x88u;
        uint32_t a2 = ((uint32_t)w2c >> 1) & 0x1f;
        uint32_t a3 = (uint32_t)obj->field08;
        uint32_t r = CALL_CDECL(0x5b9170, a1, a2, a3, 0);
        return r & 0xffff0000u;
    }
}
