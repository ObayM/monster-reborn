#include "../decomp.h"

/* constructs a 16-byte object by zeroing its four words */
typedef struct ZeroObj ZeroObj;
struct ZeroObj {
    uint32_t f0; /* 0x00 */
    uint32_t f4; /* 0x04 */
    uint32_t f8; /* 0x08 */
    uint32_t fc; /* 0x0c */
};
_Static_assert(offsetof(ZeroObj, f0) == 0 && offsetof(ZeroObj, f4) == 4 &&
               offsetof(ZeroObj, f8) == 8 && offsetof(ZeroObj, fc) == 0xc, "ZeroObj");

GAME_FN(0x4137b0, THISCALL, ZeroObj *, Deque_ConstructIterator, (ZeroObj *self)) {
    self->f0 = 0;
    self->f4 = 0;
    self->f8 = 0;
    self->fc = 0;
    return self;
}
