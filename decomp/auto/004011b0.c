#include "../types/session.h"

/* Frees one found host's description and addresses. */
GAME_FN(0x4011b0, THISCALL, void, Session_ReleaseHost, (SessionHost *host)) {
    uint32_t desc = host->desc;
    if (desc != 0) {
        uint32_t inner = FIELD(uint32_t, desc, 0x30);
        if (inner != 0) {
            CALL(Mem_Free, inner);
            desc = host->desc;
            FIELD(uint32_t, desc, 0x30) = 0;
        }
        desc = host->desc;
        if (desc != 0) {
            CALL(Mem_Free, desc);
            host->desc = 0;
        }
    }

    uint32_t address = host->host_address;
    if (address != 0) {
        uint32_t vtbl = *(uint32_t *)address;
        CALL_STD(*(uint32_t *)(vtbl + 8), address);
        host->host_address = 0;
    }

    address = host->device_address;
    if (address != 0) {
        uint32_t vtbl = *(uint32_t *)address;
        CALL_STD(*(uint32_t *)(vtbl + 8), address);
        host->device_address = 0;
    }
}
