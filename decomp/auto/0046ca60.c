#include "../decomp.h"

/* constructs a 16-byte temporary string in the real outgoing stack slot, then passes it plus val to a method */
GAME_FN(0x46ca60, THISCALL, uint32_t, TrunkPanel_SetCount, (uint8_t *self, uint32_t idx, uint32_t val)) {
    uint32_t byval[5];
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *buf = (uint8_t *)byval;
    uint8_t *val_slot = ((uint8_t *)byval + 16);
    uint8_t *arg2_slot = frame + 0x10;
    uint32_t saved_val = val;
    uint32_t saved_idx = idx;
    uint32_t esi_addr;

    *(uint32_t *)val_slot = saved_val;

    esi_addr = (uint32_t)(uintptr_t)self + saved_idx * 0xd8u;
    *(uint32_t *)arg2_slot = (uint32_t)(uintptr_t)buf;
    *(uint8_t *)(uintptr_t)(esi_addr + 0x3cecu) = (saved_val != 0) ? 1 : 0;

    CALL(String_Construct, (uint32_t)(uintptr_t)buf, STR(0x5ec404, "%2d"), (uint32_t)(uintptr_t)arg2_slot);

    {
        uint32_t *w = (uint32_t *)buf;
        uint32_t last = *(uint32_t *)val_slot;
        return CALL(Label_SetNumber,
                         (uint32_t)(uintptr_t)(esi_addr + 0x3ce8u),
                         w[0], w[1], w[2], w[3], last);
    }
}
