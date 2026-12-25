#include "../decomp.h"

/* stores a pointer into a field, returning E_INVALIDARG if it is null */
GAME_FN(0x401220, THISCALL, uint32_t, Session_SetPeer, (void *self, uint32_t value)) {
    if (value == 0) {
        return 0x80070057u;
    }
    FIELD(uint32_t, self, 0x4) = value;
    return 0;
}
