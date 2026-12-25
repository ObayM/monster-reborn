#include "../decomp.h"

/* If no handle is set, or a virtual check on the object fails, notify via Session_Reset. */
GAME_FN(0x401710, THISCALL, void, Session_CancelSearch, (uint8_t *self, uint32_t param)) {
    uint32_t handle = FIELD(uint32_t, self, 0x274);

    if (handle == 0) {
        CALL(Session_Reset, self, param);
        return;
    }

    uint32_t obj = FIELD(uint32_t, self, 0x4);
    uint32_t vtable = FIELD(uint32_t, (void *)obj, 0);
    uint32_t fn = FIELD(uint32_t, (void *)vtable, 0x14);

    if ((int32_t)CALL_STD(fn, obj, handle, 0) < 0) {
        CALL(Session_Reset, self, param);
    }
}
