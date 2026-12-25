#include "../decomp.h"

/* move-assign for an owning array pointer: frees old array (with element destructor loop) and takes ownership from source */
typedef struct OwnedArr OwnedArr;
struct OwnedArr {
    uint32_t pad0;  /* 0x00 */
    uint8_t *ptr;   /* 0x04 */
    uint8_t owns;   /* 0x08 */
};
_Static_assert(offsetof(OwnedArr, ptr) == 4 && offsetof(OwnedArr, owns) == 8, "OwnedArr");

GAME_FN(0x549f30, THISCALL, OwnedArr *, OwnedArr_MoveAssign, (OwnedArr *self, OwnedArr *src)) {
    if (self != src) {
        uint8_t *p = self->ptr;
        if (p != NULL && self->owns != 0) {
            if (p != NULL) {
                uint32_t cnt = *(uint32_t *)(p - 4);
                CALL(VectorDtorIterator_5c3c2d, p, 0x10, cnt, AT_RefStr_Release);
                CALL(sub_54a2d0, p - 4);
            }
            self->owns = 0;
        }
        self->ptr = NULL;
        self->ptr = src->ptr;
        self->owns = src->owns;
        src->owns = 0;
    }
    return self;
}
