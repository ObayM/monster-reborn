#include "../types/image_list.h"

/* destroys each OwnedPtr in the range, the deleting destructor of anyone who is there */
GAME_FN(0x413a00, STDCALL, void, OwnVec_DestroyRange, (char *first, char *last)) {
    while (first != last) {
        OwnedPtr *slot = (OwnedPtr *)first;
        if (slot->owns && slot->ptr) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, slot->ptr, 0), 0), slot->ptr, 1);
        }
        first += 8;
    }
}
