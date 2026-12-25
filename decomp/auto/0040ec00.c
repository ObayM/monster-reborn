#include "../decomp.h"

/* initializes an indexed slot: replaces old payload, allocates/constructs a new object, and invokes virtuals with the constructed stack struct */
GAME_FN(0x40ec00, THISCALL, uint32_t, ImageList_Load, (uint8_t *self, uint32_t index)) {
    uint32_t idx = index;
    uint32_t table = FIELD(uint32_t, self, 0x60);
    uint8_t *entry = (uint8_t *)(table + idx * 8u);
    uint32_t *arg_slot = (uint32_t *)((uint8_t *)guest_frame() + 0x20);
    uint32_t alloc_ptr;
    uint32_t ctor_ret;
    uint32_t argbuf[4];
    uint32_t src_table;
    uint32_t src;
    uint32_t array_ret;
    uint8_t *obj;
    uint32_t vtbl;
    uint32_t result;

    if (FIELD(uint8_t, entry, 0) != 0) {
        uint32_t old = CALL(OwnedPtr_Detach, entry);
        if (old != 0) {
            uint32_t old_vtbl = FIELD(uint32_t, (uint8_t *)old, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)old_vtbl, 0), (uint8_t *)old, 1u);
        }
    } else {
        FIELD(uint8_t, entry, 0) = 0;
        FIELD(uint32_t, entry, 4) = 0;
    }

    alloc_ptr = CALL(Mem_Alloc, 0x80u);
    *arg_slot = alloc_ptr;

    if (alloc_ptr != 0) {
        ctor_ret = CALL(Surface_Construct, (uint8_t *)alloc_ptr);
    } else {
        ctor_ret = 0;
    }

    FIELD(uint32_t, entry, 4) = ctor_ret;
    FIELD(uint8_t, entry, 0) = 1;

    src_table = FIELD(uint32_t, self, 0x08);
    src = FIELD(uint32_t, (uint8_t *)src_table, idx * 8u);

    argbuf[0] = ORIG_STACK(uint32_t, -0x14);
    argbuf[1] = ORIG_STACK(uint32_t, -0x10);
    argbuf[2] = ORIG_STACK(uint32_t, -0x0c);
    argbuf[3] = ORIG_STACK(uint32_t, -0x08);

    CALL(String_Construct, (uint8_t *)argbuf, (uint8_t *)src, (uint8_t *)arg_slot);

    array_ret = CALL(ImageList_GetSlot, self + 0x5c, idx);
    obj = (uint8_t *)CALL(SharedRef_GetObject, (uint8_t *)array_ret);
    vtbl = FIELD(uint32_t, obj, 0);
    result = CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x54), obj,
                       argbuf[0], argbuf[1], argbuf[2], argbuf[3], 1u);

    if (FIELD(uint8_t, self, 0x6c) != 0) {
        uint32_t table2 = FIELD(uint32_t, self, 0x60);
        uint32_t entry_obj = FIELD(uint32_t, (uint8_t *)(table2 + idx * 8u), 4);
        uint32_t own_vtbl = FIELD(uint32_t, (uint8_t *)entry_obj, 0);
        uint32_t a = FIELD(uint32_t, self, 0x70);
        uint32_t b = FIELD(uint32_t, self, 0x74);
        uint32_t c = FIELD(uint32_t, self, 0x78);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)own_vtbl, 0x60), (uint8_t *)entry_obj, a, b, c);
    }

    return result;
}
