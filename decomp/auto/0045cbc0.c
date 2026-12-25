#include "../decomp.h"

/* builds a shared rep with an 8-byte header (this[1], this[2]) followed by p2's buffer bytes,
   bumps *p3 by 8, and swaps the rep into p2 (freeing the temporary rep if it was not moved) */
GAME_FN(0x45cbc0, THISCALL, uint32_t, CryptHeader_Prepend, (uint32_t *self, uint32_t *p2, uint32_t *p3)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t local_addr = (uint32_t)(frame + 0x10);
    volatile uint32_t *loc = (volatile uint32_t *)(frame + 0x10);
    volatile uint32_t *src = (volatile uint32_t *)p2;
    volatile uint32_t *len = (volatile uint32_t *)p3;
    uint32_t *buf;
    uint32_t cnt, i, ax, vt, prev;
    uint32_t *s, *d;
    uint8_t *sb, *db;

    buf = (uint32_t *)CALL(Mem_Alloc, *len + 8);
    loc[1] = (uint32_t)buf;
    loc[0] = ADDR(SharedBytes_Vtable);
    loc[3] = local_addr;
    loc[2] = local_addr;

    buf[0] = self[1];
    buf[1] = self[2];

    cnt = *len;
    s = (uint32_t *)src[1];
    d = buf + 2;
    for (i = cnt >> 2; i != 0; i--) {
        *d++ = *s++;
    }
    sb = (uint8_t *)s;
    db = (uint8_t *)d;
    for (i = cnt & 3; i != 0; i--) {
        *db++ = *sb++;
    }

    *len = *len + 8;

    if ((uint32_t)p2 != local_addr) {
        vt = src[0];
        CALL_THIS(((uint32_t *)vt)[1], p2);
        ax = loc[2];
        if (ax != 0) {
            src[2] = local_addr;
            prev = loc[3];
            src[3] = prev;
            *(volatile uint32_t *)(prev + 8) = (uint32_t)p2;
            ax = loc[2];
            loc[3] = (uint32_t)p2;
        }
        src[1] = loc[1];
    } else {
        ax = loc[2];
    }

    loc[0] = ADDR(SharedBytes_Vtable);

    if (ax != 0) {
        if (ax == local_addr) {
            CALL(Mem_Free, loc[1]);
            return 0;
        }
        *(volatile uint32_t *)(ax + 0xc) = loc[3];
        *(volatile uint32_t *)(loc[3] + 8) = loc[2];
    }
    return 0;
}
