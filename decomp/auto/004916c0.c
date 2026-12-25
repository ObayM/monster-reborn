#include "../decomp.h"

/* scalar deleting destructor for an audio stream object; releases the stream and global buffers */
GAME_FN(0x4916c0, THISCALL, uint32_t, AcmReader_Delete, (uint32_t self, uint32_t flags)) {
    uint32_t adjusted = self - *(uint32_t *)(self - 4u);
    uint32_t p = adjusted - 0x40u;

    uint32_t vt0 = *(uint32_t *)p;
    uint32_t vtbl_off = *(uint32_t *)(vt0 + 4u);
    *(uint32_t *)(p + vtbl_off) = ADDR(AcmReader_Vtable);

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
    uint32_t globalFree = IMPORT(GlobalFree);
    if (mem30 != 0u) {
        CALL_STD(globalFree, mem30);
    }

    uint32_t mem20 = *(uint32_t *)(p + 0x20u);
    if (mem20 != 0u) {
        CALL_STD(globalFree, mem20);
    }

    *(uint32_t *)(p + 0x40u) = ADDR(AudioReader_BaseVtable);

    if ((flags & 1u) != 0u) {
        CALL(Mem_Free, p);
    }

    return p;
}
