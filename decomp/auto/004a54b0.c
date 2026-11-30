#include "../decomp.h"

/* closes find handle, file handle, and deletes owned object */
GAME_FN(0x4a54b0, THISCALL, void, sub_4a54b0, (void *self)) {
    if (FIELD(uint32_t, self, 0x24) != 0xffffffff) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da188), FIELD(uint32_t, self, 0x24));
        FIELD(uint32_t, self, 0x24) = 0xffffffff;
    }
    if (FIELD(uint32_t, self, 0x34) != 0xffffffff) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), FIELD(uint32_t, self, 0x34));
        FIELD(uint32_t, self, 0x34) = 0xffffffff;
    }
    if (FIELD(void *, self, 0x2c) != NULL) {
        void *obj = FIELD(void *, self, 0x2c);
        CALL_THIS(*(uint32_t *)*(uint32_t *)obj, obj, 1);
        FIELD(uint32_t, self, 0x2c) = 0;
    }
}
