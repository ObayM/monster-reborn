#include "../decomp.h"

/* repositions the interface at +0x1ac with a 10000-scaled value and returns its final status */
static uint32_t vtbl_entry_54c860(uint32_t obj, uint32_t off) {
    uint32_t vt = FIELD(uint32_t, (void *)(uintptr_t)obj, 0);
    return FIELD(uint32_t, (void *)(uintptr_t)vt, off);
}

GAME_FN(0x54c860, THISCALL, uint32_t, Movie_Seek, (uint8_t *self, int32_t arg))
{
    uint32_t iface = FIELD(uint32_t, self, 0x1ac);
    uint32_t status, caps[2];

    if (iface == 0) {
        return 0xffffffffu;
    }

    CALL_STD(vtbl_entry_54c860(iface, 0x18), iface, &status);

    iface = FIELD(uint32_t, self, 0x1ac);
    CALL_STD(vtbl_entry_54c860(iface, 0x20), iface, caps);

    iface = FIELD(uint32_t, self, 0x1ac);
    CALL_STD(vtbl_entry_54c860(iface, 0x1c), iface, 0u);

    iface = FIELD(uint32_t, self, 0x1ac);
    uint32_t vt = FIELD(uint32_t, (void *)(uintptr_t)iface, 0);

    uint64_t pos = GCALL_(guest_call64, CONV_STD, AT_Crt_Multiply64, arg, arg >> 31, 0x2710u, 0u);
    CALL_STD(FIELD(uint32_t, (void *)(uintptr_t)vt, 0x28), iface, (uint32_t)pos, (uint32_t)(pos >> 32));

    iface = FIELD(uint32_t, self, 0x1ac);
    CALL_STD(vtbl_entry_54c860(iface, 0x20), iface, self + 0x198);

    iface = FIELD(uint32_t, self, 0x1ac);
    return CALL_STD(vtbl_entry_54c860(iface, 0x1c), iface, status);
}
