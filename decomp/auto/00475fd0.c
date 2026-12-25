#include "../decomp.h"

typedef struct SharedRef475 SharedRef475;
struct SharedRef475 {
    void **vtbl;            /* 0x00 */
    uint32_t obj;           /* 0x04 */
    SharedRef475 *next;     /* 0x08 */
    SharedRef475 *prev;     /* 0x0c */
};
_Static_assert(offsetof(SharedRef475, obj) == 4 && offsetof(SharedRef475, next) == 8 && offsetof(SharedRef475, prev) == 0xc, "SharedRef475");

/* removes every element whose object's state (+0xc4) is 4 from a vector of 16-byte shared refs (begin +0x14, end +0x18) */
GAME_FN(0x475fd0, THISCALL, void, WindowStack_RemoveClosed, (uint32_t self)) {
    SharedRef475 *cur = FIELD(SharedRef475 *, self, 0x14);
    if (cur == FIELD(SharedRef475 *, self, 0x18)) return;
    do {
        if (FIELD(int32_t, cur->obj, 0xc4) == 4) {
            SharedRef475 *end = FIELD(SharedRef475 *, self, 0x18);
            SharedRef475 *src = cur + 1;
            if (src != end) {
                do {
                    SharedRef475 *dst = src - 1;
                    if (dst != src) {
                        CALL_THIS(((uint32_t *)dst->vtbl)[1], dst);
                        if (src->next != NULL) {
                            dst->next = src;
                            dst->prev = src->prev;
                            src->prev->next = dst;
                            src->prev = dst;
                        }
                        dst->obj = src->obj;
                    }
                    src++;
                } while (src != end);
            }
            end = FIELD(SharedRef475 *, self, 0x18);
            for (SharedRef475 *p = end - 1; p != end; p++) {
                CALL_THIS(((uint32_t *)p->vtbl)[0], p, 0);
            }
            FIELD(SharedRef475 *, self, 0x18) = FIELD(SharedRef475 *, self, 0x18) - 1;
        } else {
            cur++;
        }
    } while (cur != FIELD(SharedRef475 *, self, 0x18));
}
