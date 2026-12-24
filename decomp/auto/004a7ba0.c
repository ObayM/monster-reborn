#include "../decomp.h"

/* returns the number of 16-byte entries between the begin and end pointers, or 0 when begin is null */
typedef struct ByteRange ByteRange;
struct ByteRange {
    uint32_t unused0; /* 0x00 */
    uint32_t begin;   /* 0x04 */
    uint32_t unused8; /* 0x08 */
    uint32_t end;     /* 0x0c */
};
_Static_assert(offsetof(ByteRange, begin) == 4 && offsetof(ByteRange, end) == 0xc, "ByteRange");

GAME_FN(0x4a7ba0, THISCALL, int32_t, ByteRange_Count_4a7ba0, (ByteRange *self)) {
    if (self->begin == 0) {
        return 0;
    }
    return (int32_t)(self->end - self->begin) >> 4;
}
