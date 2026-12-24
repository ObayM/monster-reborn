#include "../decomp.h"

/* advances a small state machine (states 0x7a..0x80) and returns the next state code */
typedef struct Obj58c080 Obj58c080;
struct Obj58c080 {
    uint16_t id;         /* 0x00 */
    uint16_t flags;      /* 0x02 */
    uint8_t mode;        /* 0x04 */
    uint8_t reserved[3]; /* 0x05 */
    uint16_t value;      /* 0x08 */
};
_Static_assert(offsetof(Obj58c080, id) == 0x00 && offsetof(Obj58c080, flags) == 0x02 &&
               offsetof(Obj58c080, mode) == 0x04 && offsetof(Obj58c080, value) == 0x08, "Obj58c080");

GAME_FN(0x58c080, CDECLCALL, uint16_t, sub_58c080, (Obj58c080 *obj)) {
    if ((obj->mode & 4) != 0) return 0;
    switch (GAME_VAR(uint8_t, 0xa55c8a)) {
    case 0x7a:
        CALL_CDECL(0x5b9170, 0x60 | (((obj->flags & 1) == 0) ? 0x8000 : 0), 1, 0, 0);
        return 1;
    case 0x7b:
        CALL_CDECL(0x5b9170, 0x60 | ((uint32_t)(obj->flags & 1) << 15), 1, 0, 0);
        return 0x7a;
    case 0x7c:
        CALL_CDECL(0x5bcf20, 1 - (uint32_t)(obj->flags & 1));
        return 0x7b;
    case 0x7d:
        CALL_CDECL(0x5bcf20, (uint32_t)(obj->flags & 1));
        return 0x7c;
    case 0x7e: {
        uint32_t r = CALL_CDECL(0x4022e0, (uint32_t)obj->value);
        CALL_CDECL(0x579020, 1 - (uint32_t)(obj->flags & 1), r, 1, 1);
        return 0x7d;
    }
    case 0x7f: {
        uint32_t r = CALL_CDECL(0x4022e0, (uint32_t)obj->value);
        CALL_CDECL(0x579020, (uint32_t)(obj->flags & 1), r, 1, 0);
        return 0x7e;
    }
    case 0x80: {
        uint32_t val, id, b, off, esi, ebx, out;
        Obj58c080 *card = obj;
        if (CALL_CDECL(0x583470, card, 0, &obj) == 0) return 0;   /* the argument's slot gets the result */
        out = (uint32_t)obj;
        esi = out & 0xff;
        ebx = (out >> 8) & 0xff;
        off = 0xd44u * (esi & 1) + 0x90u * ebx;
        if ((*(uint32_t *)(0xa55d74u + off) & 0xfff) == 0) return 0;
        if ((*(uint8_t *)(0xa55d7au + off) & 2) != 0) return 0;
        if (CALL_CDECL(0x583510, card, esi, ebx) == 0) return 0;
        val = *(uint16_t *)(0xa55d74u + off) & 0xfff;
        card->value = (uint16_t)val;
        CALL_CDECL(0x574f40, card, esi, ebx, 0);
        CALL_CDECL(0x578430, esi, val);
        CALL_CDECL(0x577950, card, esi, ebx, 0);
        id = CALL_CDECL(0x4022e0, (uint32_t)card->id) & 0xffff;
        if (id == 0x485) {
            b = CALL_CDECL(0x4025d0, val);
            if ((uint16_t)b < 0x15 && CALL_CDECL(0x567620, val, 0xffffffffu) != 0)
                return 0x7f;
            return 0;
        }
        if (id == 0x486) {
            b = CALL_CDECL(0x4025d0, val);
            return ((uint16_t)(b - 0x15) == 0) ? 0x7f : 0;
        }
        return 0;
    }
    default:
        return 0;
    }
}
