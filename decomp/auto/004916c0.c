#include "../decomp.h"

/* scalar deleting destructor for an audio stream object; releases the stream and global buffers */
GAME_FN(0x4916c0, THISCALL, uint32_t, sub_4916c0, (uint32_t self, uint32_t flags)) {
    uint32_t adjusted = self - *(uint32_t *)(self - 4u);
    uint32_t p = adjusted - 0x40u;

    uint32_t vt0 = *(uint32_t *)p;
    uint32_t vtbl_off = *(uint32_t *)(vt0 + 4u);
    *(uint32_t *)(p + vtbl_off) = 0x5dbf24u;

    uint32_t vt1 = *(uint32_t *)p;
    uint32_t vtbl_off2 = *(uint32_t *)(vt1 + 4u);
    *(uint32_t *)(p + vtbl_off2 - 4u) = vtbl_off2 - 0x40u;

    uint32_t obj = *(uint32_t *)(p + 0x34u);
    if (obj != 0u) {
        uint32_t obj_vtbl = *(uint32_t *)obj;
        CALL_THIS(*(uint32_t *)(obj_vtbl + 8u), obj, 1u);
    }

    uint32_t stream = *(uint32_t *)(p + 0x1cu);
    if (stream != 0u) {
        CALL_STD(0x5cff24u, stream, 0u);
    }

    uint32_t mem30 = *(uint32_t *)(p + 0x30u);
    uint32_t globalFree = GAME_VAR(uint32_t, 0x5da1a0);
    if (mem30 != 0u) {
        CALL_STD(globalFree, mem30);
    }

    uint32_t mem20 = *(uint32_t *)(p + 0x20u);
    if (mem20 != 0u) {
        CALL_STD(globalFree, mem20);
    }

    *(uint32_t *)(p + 0x40u) = 0x5dbf58u;

    if ((flags & 1u) != 0u) {
        CALL_CDECL(0x54a2d0u, p);
    }

    return p;
}
