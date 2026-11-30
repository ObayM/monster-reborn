#include "../decomp.h"

/* clears an owner flag and object pointer; if the flag was set, deletes the object via vtable[0](1) */
GAME_FN(0x481e90, THISCALL, void, OwnedPtr_Release_481e90, (uint8_t *self)) {
    uint8_t flag = FIELD(uint8_t, self, 0);
    FIELD(uint8_t, self, 0) = 0;
    if (flag == 0) {
        FIELD(uint32_t, self, 4) = 0;
    } else {
        uint32_t *obj = FIELD(uint32_t *, self, 4);
        FIELD(uint32_t, self, 4) = 0;
        if (obj != NULL) {
            CALL_THIS(*(uint32_t *)obj[0] == 0 ? 0 : ((uint32_t *)obj[0])[0], obj, 1);
        }
    }
}
