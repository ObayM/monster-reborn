#include "../decomp.h"

/* Deletes the objects and empties the vector but keeps its buffer. */
GAME_FN(0x41cdc0, THISCALL, void, OwnVec_DeleteAll, (uint32_t self)) {
    uint32_t end = FIELD(uint32_t, self, 8);
    uint32_t begin = FIELD(uint32_t, self, 4);
    for (uint32_t entry = begin; entry != end; entry += 8) {
        if (FIELD(uint8_t, entry, 0) != 0) {
            uint32_t obj = FIELD(uint32_t, entry, 4);
            if (obj != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, 1);
            }
        }
    }
    FIELD(uint32_t, self, 8) = begin;
}
