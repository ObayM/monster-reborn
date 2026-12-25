/* 8-byte header added to and checked on buffers */
#include "../decomp.h"

/* builds a shared rep with an 8-byte header (self[1], self[2]) followed by holder's bytes,
   adds 8 to *length, and swaps the rep into holder (freeing the temporary rep if it was not moved) */
GAME_FN(0x45cbc0, THISCALL, uint32_t, CryptHeader_Prepend, (uint32_t *self, uint32_t *holder, uint32_t *length)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t rep_addr = (uint32_t)(frame + 0x10);
    volatile uint32_t *rep = (volatile uint32_t *)rep_addr;
    volatile uint32_t *ref = (volatile uint32_t *)holder;
    volatile uint32_t *size = (volatile uint32_t *)length;
    uint32_t *buf;
    uint32_t count, i, next, vtbl, prev;
    uint32_t *src, *dst;
    uint8_t *byte_src, *byte_dst;

    buf = (uint32_t *)CALL(Mem_Alloc, *size + 8);
    rep[1] = (uint32_t)buf;
    rep[0] = ADDR(SharedBytes_Vtable);
    rep[3] = rep_addr;
    rep[2] = rep_addr;

    buf[0] = self[1];
    buf[1] = self[2];

    count = *size;
    src = (uint32_t *)ref[1];
    dst = buf + 2;
    for (i = count >> 2; i != 0; i--) {
        *dst++ = *src++;
    }
    byte_src = (uint8_t *)src;
    byte_dst = (uint8_t *)dst;
    for (i = count & 3; i != 0; i--) {
        *byte_dst++ = *byte_src++;
    }

    *size = *size + 8;

    if ((uint32_t)holder != rep_addr) {
        vtbl = ref[0];
        CALL_THIS(((uint32_t *)vtbl)[1], holder);
        next = rep[2];
        if (next != 0) {
            ref[2] = rep_addr;
            prev = rep[3];
            ref[3] = prev;
            *(volatile uint32_t *)(prev + 8) = (uint32_t)holder;
            next = rep[2];
            rep[3] = (uint32_t)holder;
        }
        ref[1] = rep[1];
    } else {
        next = rep[2];
    }

    rep[0] = ADDR(SharedBytes_Vtable);

    if (next != 0) {
        if (next == rep_addr) {
            CALL(Mem_Free, rep[1]);
            return 0;
        }
        *(volatile uint32_t *)(next + 0xc) = rep[3];
        *(volatile uint32_t *)(rep[3] + 8) = rep[2];
    }
    return 0;
}

/* Returns nonzero if the header didn't match. */
GAME_FN(0x45ccf0, THISCALL, uint32_t, CryptHeader_Strip, (uint8_t *self, uint32_t *key_ptr, uint32_t *byte_count)) {
    uint32_t differs = CALL(CryptHeader_Differs, self, *key_ptr);
    *byte_count -= 8;
    *key_ptr += 8;
    return differs;
}

/* returns 0 if the key (int at +4, char at +0) matches this's (int at +8, char at +4), else 1 */
GAME_FN(0x45cd20, THISCALL, uint32_t, CryptHeader_Differs, (uint8_t *self, uint8_t *other)) {
    if (FIELD(int32_t, other, 4) == FIELD(int32_t, self, 8) && FIELD(uint8_t, other, 0) == FIELD(uint8_t, self, 4)) return 0;
    return 1;
}

GAME_EMPTY_INIT(0x45cdd0, CryptHeader_StaticInit)
GAME_EMPTY_INIT(0x45ce00, CryptHeader_StaticInit2)
