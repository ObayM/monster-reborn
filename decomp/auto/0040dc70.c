#include "../decomp.h"

static uint32_t sr_r32(uint32_t addr) {
    return *(volatile uint32_t *)addr;
}
static void sr_w32(uint32_t addr, uint32_t value) {
    *(volatile uint32_t *)addr = value;
}

/* Detaches and re-links an embedded shared-reference node into its sharing ring. */
GAME_FN(0x40dc70, THISCALL, uint32_t, sub_40dc70, (uint32_t self, uint32_t _arg0, uint32_t _arg1, uint32_t _arg2, uint32_t _arg3)) {
    uint32_t frame = (uint32_t)guest_frame();
    uint32_t node = self + 0x4c;
    uint32_t local = frame + 0x14;
    uint32_t eax;

    if (node != local) {
        uint32_t vtbl = sr_r32(node);
        CALL_THIS(sr_r32(vtbl + 4), (void *)node);

        eax = sr_r32(frame + 0x1c);
        if (eax != 0) {
            sr_w32(node + 0x8, local);
            uint32_t prev = sr_r32(frame + 0x20);
            sr_w32(node + 0xc, prev);
            sr_w32(prev + 0x8, node);
            eax = sr_r32(frame + 0x1c);
            sr_w32(frame + 0x20, node);
        }

        uint32_t obj = sr_r32(frame + 0x18);
        sr_w32(node + 0x4, obj);
    } else {
        eax = sr_r32(frame + 0x1c);
    }

    sr_w32(frame + 0x14, 0x5da558);

    if (eax == 0) {
        return 0;
    }

    if (eax != local) {
        uint32_t prev = sr_r32(frame + 0x20);
        sr_w32(eax + 0xc, prev);
        uint32_t next_prev = sr_r32(frame + 0x20);
        uint32_t obj = sr_r32(frame + 0x1c);
        sr_w32(next_prev + 0x8, obj);
        return obj;
    }

    uint32_t obj = sr_r32(frame + 0x18);
    if (obj != 0) {
        uint32_t vtbl = sr_r32(obj);
        return CALL_THIS(sr_r32(vtbl + 4), (void *)obj, 1);
    }
    return eax;
}
