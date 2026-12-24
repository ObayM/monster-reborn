#include "../decomp.h"

/* checks a banner's resource gate and advances the global 0xa55c8a cursor; returns 0x7f on success */
typedef struct Banner588830 Banner588830;
struct Banner588830 {
    uint8_t pad0[2];    /* 0x00 */
    uint8_t flags;      /* 0x02 */
    uint8_t pad3;       /* 0x03 */
    uint16_t count;     /* 0x04 */
    uint16_t list[1];   /* 0x06 */
};
_Static_assert(offsetof(Banner588830, flags) == 0x02, "flags");
_Static_assert(offsetof(Banner588830, count) == 0x04, "count");
_Static_assert(offsetof(Banner588830, list) == 0x06, "list");

GAME_FN(0x588830, CDECLCALL, uint16_t, sub_588830, (Banner588830 *p)) {
    uint32_t gate = CALL_CDECL(0x5709d0, (uint32_t)(p->flags & 1), 0x60fu);
    if (p->count & 4u) return 0;

    if (CALL_CDECL(0x570bb0, (uint32_t)(p->flags & 1)) == 0) return 0;

    uint16_t cursor;
    switch (GAME_VAR(uint8_t, 0xa55c8a)) {
    case 0x7f:
        cursor = GAME_VAR(uint16_t, 0xa55c8a);
        break;
    case 0x80:
        cursor = GAME_VAR(uint16_t, 0xa55c8a) & 0xffu;
        GAME_VAR(uint16_t, 0xa55c8a) = cursor;
        break;
    default:
        return 0;
    }

    if ((cursor & 0xff00u) >= (((uint32_t)p->count >> 5) & 0x700u)) return 0;

    if (gate != 0) {
        /* the original reuses its argument slot for the output */
        uint32_t out = (uint32_t)(uintptr_t)p;
        if (CALL_CDECL(0x583470, p, (uint32_t)(cursor >> 8), &out) != 0)
            CALL_CDECL(0x577950, p, out & 0xffu, (out >> 8) & 0xffu, 0u);
    } else {
        uint32_t idx = ((uint32_t)p->count >> 13) - (uint32_t)(cursor >> 8) - 1u;
        uint32_t found = CALL_CDECL(0x5687d0, (uint32_t)p->list[idx]);
        if (((found >> 8) & 0xffu) == 0x0eu) {
            uint32_t ptr = CALL_CDECL(0x5700f0, found & 0xffu, 0x0eu, found >> 16);
            uint32_t bit = (*(uint32_t *)ptr >> 12) & 1u;
            CALL_CDECL(0x575fe0, bit, ptr, (uint32_t)((uint32_t)(p->flags & 1) != bit));
        }
    }

    uint16_t g = GAME_VAR(uint16_t, 0xa55c8a);
    GAME_VAR(uint16_t, 0xa55c8a) = (uint16_t)(((g & 0xff00u) + 0x100u) ^ (g & 0xffu));
    return 0x7f;
}
