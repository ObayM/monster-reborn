#include "../decomp.h"

/* destructor: tears down a vector of 8-byte {flag, owned object} entries, then the base part */
GAME_FN(0x55ff60, THISCALL, uint32_t, SoundList_Destruct, (uint32_t *self)) {
    char *end;
    char *slot;
    self[0] = ADDR(SoundList_Vtable);
    CALL(SoundList_Clear, self);
    end = (char *)self[0x19];
    slot = (char *)self[0x18];
    for (; slot != end; slot += 8) {
        if (*slot != 0) {
            uint32_t *sound = *(uint32_t **)(slot + 4);
            if (sound != 0) {
                CALL_THIS(((uint32_t *)*sound)[0], sound, 1);
            }
        }
    }
    CALL(Mem_Free, self[0x18]);
    self[0x18] = 0;
    self[0x19] = 0;
    self[0x1a] = 0;
    return CALL(AssetList_Destruct, self);
}
