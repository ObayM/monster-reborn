#include "../pixels.h"
#include "../types/session.h"

/* destructs an object, freeing its critical section and owned sub-objects */
GAME_FN(0x4010f0, THISCALL, void, Session_Destruct, (Session *self)) {
    self->vtbl = ADDR(Session_Vtable);
    CALL(Session_ClearHosts, self);
    WIN32(DeleteCriticalSection, self->lock);

    uint32_t desc = self->hosts.desc;
    if (desc != 0) {
        uint32_t inner = FIELD(uint32_t, desc, 0x30);
        if (inner != 0) {
            CALL(Mem_Free, inner);
            desc = self->hosts.desc;
            FIELD(uint32_t, desc, 0x30) = 0;
        }
        desc = self->hosts.desc;
        if (desc != 0) {
            CALL(Mem_Free, desc);
            self->hosts.desc = 0;
        }
    }

    uint32_t address = self->hosts.host_address;
    if (address != 0) {
        uint32_t vtbl = *(uint32_t *)address;
        CALL_STD(*(uint32_t *)(vtbl + 8), address);
        self->hosts.host_address = 0;
    }

    address = self->hosts.device_address;
    if (address != 0) {
        uint32_t vtbl = *(uint32_t *)address;
        CALL_STD(*(uint32_t *)(vtbl + 8), address);
        self->hosts.device_address = 0;
    }
}
