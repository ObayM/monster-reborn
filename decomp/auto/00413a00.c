#include "../decomp.h"

/* destroys each element in range [first,last) with 8-byte stride: if flag byte set and object pointer non-null, calls its vtable[0] with 1 (deleting destructor) */
GAME_FN(0x413a00, STDCALL, void, Range_DestroyObjects_413a00, (char *first, char *last)) {
    while (first != last) {
        if (*first != 0) {
            uint32_t *obj = FIELD(uint32_t *, first, 4);
            if (obj) {
                CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
            }
        }
        first += 8;
    }
}
