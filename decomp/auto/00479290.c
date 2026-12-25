#include "../decomp.h"

/* copies a range of 0x10-byte shared-ref elements [begin,end) into dest, returning the end of the written range */
GAME_FN(0x479290, STDCALL, uint32_t, Vector_CopyStringRefs, (uint32_t begin, uint32_t end, uint32_t dest)) {
    for (; begin != end; begin += 0x10, dest += 0x10) {
        CALL(SharedRef_CopyString, dest, begin);
    }
    return dest;
}
