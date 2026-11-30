#include "../decomp.h"

/* counts elements across three vectors (16-byte entries) whose pointed-to object has a nonzero field at 0x44 */
GAME_FN(0x465280, THISCALL, int32_t, CountActiveEntries_465280, (uint32_t this_)) {
    int32_t count = 0;
    uint32_t vec = this_ + 0x20;
    int32_t n = 3;
    do {
        uint32_t begin = FIELD(uint32_t, vec, 4);
        int32_t i = 0;
        uint32_t off = 0;
        for (;;) {
            int32_t size;
            if (begin == 0) {
                size = 0;
            } else {
                size = ((int32_t)(FIELD(uint32_t, vec, 8) - begin)) >> 4;
            }
            if (i >= size) break;
            uint32_t obj = FIELD(uint32_t, begin + off, 4);
            if (FIELD(uint32_t, obj, 0x44) != 0) {
                count++;
            }
            i++;
            off += 0x10;
        }
        vec += 0x10;
        n--;
    } while (n != 0);
    return count;
}
