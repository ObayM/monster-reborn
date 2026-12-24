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

GAME_FN(0x588830, CDECLCALL, uint32_t, sub_588830, (Banner588830 *p)) {
    uint32_t eax;
    uint32_t edi;
    uint16_t cx;

    edi = CALL_CDECL(0x5709d0, (uint32_t)(p->flags & 1), 0x60fu);
    eax = (edi & 0xffffff00u) | (uint32_t)(p->count & 0xffu);
    if (eax & 4u) goto fail;

    eax = CALL_CDECL(0x570bb0, (uint32_t)(p->flags & 1));
    if (eax == 0) goto fail;

    eax = (uint32_t)(GAME_VAR(uint16_t, 0xa55c8a) & 0xffu);
    eax -= 0x7fu;
    if (eax == 0) {
        cx = GAME_VAR(uint16_t, 0xa55c8a);
    } else {
        eax -= 1u;
        if (eax != 0) goto fail;
        cx = (uint16_t)(GAME_VAR(uint16_t, 0xa55c8a) & 0xffu);
        GAME_VAR(uint16_t, 0xa55c8a) = cx;
    }

    eax = (eax & 0xffff0000u) | (uint32_t)p->count;
    if (((uint32_t)cx & 0xff00u) >= (((uint32_t)p->count >> 5) & 0x700u)) goto fail;

    if (edi != 0) {
        uint32_t outslot = (uint32_t)((uint8_t *)guest_frame() + 0xc);
        uint32_t ok = CALL_CDECL(0x583470, (uint32_t)p,
                                 ((uint32_t)cx >> 8) & 0xffu, outslot);
        if (ok != 0) {
            uint32_t out = *(uint32_t *)((uint8_t *)guest_frame() + 0xc);
            eax = CALL_CDECL(0x577950, (uint32_t)p, out & 0xffu,
                             (out >> 8) & 0xffu, 0u);
        } else {
            eax = 0;
        }
    } else {
        uint32_t idx = ((uint32_t)p->count >> 13)
                     - (((uint32_t)cx >> 8) & 0xffu) - 1u;
        uint16_t key = p->list[idx];
        eax = CALL_CDECL(0x5687d0, (uint32_t)key);
        if (((eax >> 8) & 0xffu) == 0x0eu) {
            uint32_t r5 = eax;
            uint32_t ptr, bit, ne;
            ptr = CALL_CDECL(0x5700f0, r5 & 0xffu, 0x0eu, r5 >> 16);
            bit = (*(uint32_t *)ptr >> 12) & 1u;
            ne = ((uint32_t)(p->flags & 1) != bit) ? 1u : 0u;
            eax = CALL_CDECL(0x575fe0, bit, ptr, ne);
        }
    }

    {
        uint16_t g = GAME_VAR(uint16_t, 0xa55c8a);
        uint32_t ecx = ((uint32_t)g & 0xff00u) + 0x100u;
        ecx ^= (uint32_t)g & 0xffu;
        GAME_VAR(uint16_t, 0xa55c8a) = (uint16_t)ecx;
    }
    eax = (eax & 0xffff0000u) | 0x7fu;
    return eax;

fail:
    eax &= 0xffff0000u;
    return eax;
}
