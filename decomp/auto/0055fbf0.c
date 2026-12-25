#include "../decomp.h"

/* looks up an object by id and stores the found node through out */
GAME_FN(0x55fbf0, THISCALL, uint32_t *, SoundSet_StoreUpperBound, (void *self, uint32_t *out, uint32_t id)) {
    *out = CALL(SoundSet_UpperBound, self, id);
    return out;
}
