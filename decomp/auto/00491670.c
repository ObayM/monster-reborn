#include "../decomp.h"

/* releases the reader this pointer owns, if the pointer is enabled and set */
GAME_FN(0x491670, THISCALL, void, AudioReaderPtr_Destruct, (uint8_t *self)) {
    if (self[0] != 0) {
        uint32_t reader = FIELD(uint32_t, self, 4);
        if (reader != 0) {
            uint32_t vtable = *(uint32_t *)reader;
            CALL_THIS(*(uint32_t *)(vtable + 8), reader, 1);
        }
    }
}
