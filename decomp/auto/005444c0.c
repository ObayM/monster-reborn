#include "../decomp.h"

/* for each 16-byte node in [first,last) other than ref: call its vtable[1], link it after ref in ref's list if ref is linked, and copy ref's field 4 */
GAME_FN(0x5444c0, CDECLCALL, void, SharedRef_FillRange, (uint32_t *first, uint32_t *last, uint32_t *ref)) {
    for (; first != last; first += 4) {
        if (first != ref) {
            CALL_THIS(((uint32_t *)first[0])[1], first);
            if (ref[2] != 0) {
                first[2] = (uint32_t)ref;
                first[3] = ref[3];
                ((uint32_t *)ref[3])[2] = (uint32_t)first;
                ref[3] = (uint32_t)first;
            }
            first[1] = ref[1];
        }
    }
}
