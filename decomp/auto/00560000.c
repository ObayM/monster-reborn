#include "../decomp.h"

typedef struct { char flag; void **obj; } TmpSlot_560000;

/* resize a vector of 8-byte {char flag; object *ptr} entries (this+0x60 begin, this+0x64 end) to the count at this+4 */
GAME_FN(0x560000, THISCALL, void, Vec_Resize_560000, (uint32_t *self)) {
    TmpSlot_560000 tmp;
    uint32_t n;
    uint32_t begin;
    uint32_t size;
    tmp.flag = 0;
    tmp.obj = 0;
    begin = FIELD(uint32_t, self, 0x60);
    n = FIELD(uint32_t, self, 4);
    size = begin ? (uint32_t)(((int32_t)(FIELD(uint32_t, self, 0x64) - begin)) >> 3) : 0;
    if (size < n) {
        CALL_THIS(0x55d580, (uint32_t)self + 0x5c, FIELD(uint32_t, self, 0x64), n - size, &tmp);
    } else if (begin != 0) {
        uint32_t end = FIELD(uint32_t, self, 0x64);
        size = (uint32_t)(((int32_t)(end - begin)) >> 3);
        if (n < size) {
            uint32_t newend = begin + n * 8;
            uint32_t p;
            for (p = newend; p != end; p += 8) {
                if (FIELD(char, p, 0) != 0) {
                    void **obj = FIELD(void **, p, 4);
                    if (obj) {
                        CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
                    }
                }
            }
            FIELD(uint32_t, self, 0x64) = newend;
        }
    }
    if (tmp.flag != 0 && tmp.obj != 0) {
        CALL_THIS(((uint32_t *)*tmp.obj)[0], tmp.obj, 1);
    }
}
