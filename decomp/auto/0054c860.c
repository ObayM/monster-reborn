#include "../decomp.h"

/* repositions the interface at +0x1ac with a 10000-scaled value and returns its final status */
static uint32_t vtbl_entry_54c860(uint32_t obj, uint32_t off) {
    uint32_t vt = FIELD(uint32_t, (void *)(uintptr_t)obj, 0);
    return FIELD(uint32_t, (void *)(uintptr_t)vt, off);
}

GAME_FN(0x54c860, THISCALL, uint32_t, sub_54c860, (uint8_t *self, int32_t arg))
{
    uint32_t iface;
    uint32_t vt;
    uint32_t sign;
    uint32_t lo;
    uint32_t p0;
    uint32_t p1;
    uint32_t hi;
    uint32_t last;
    uint32_t retval;
    int32_t value;
    uint8_t *frame = (uint8_t *)guest_frame();

    (void)arg;
    iface = FIELD(uint32_t, self, 0x1ac);
    if (iface == 0) {
        return 0xffffffffu;
    }

    CALL_STD(vtbl_entry_54c860(iface, 0x18), iface,
             (uint32_t)(uintptr_t)(frame + 0x4));

    iface = FIELD(uint32_t, self, 0x1ac);
    CALL_STD(vtbl_entry_54c860(iface, 0x20), iface,
             (uint32_t)(uintptr_t)(frame + 0x8));

    iface = FIELD(uint32_t, self, 0x1ac);
    CALL_STD(vtbl_entry_54c860(iface, 0x1c), iface, 0u);

    value = FIELD(int32_t, frame, 0x14);
    iface = FIELD(uint32_t, self, 0x1ac);
    vt = FIELD(uint32_t, (void *)(uintptr_t)iface, 0);

    sign = (value < 0) ? 0xffffffffu : 0u;
    lo = CALL_STD(0x5c4f40, (uint32_t)value, sign, 0x2710u, 0u);

    p0 = (((uint32_t)value) & 0xffffu) * 0x2710u;
    p1 = (((uint32_t)value) >> 16) * 0x2710u;
    hi = (p1 >> 16) + ((lo < p0) ? 1u : 0u);
    if (value < 0) {
        hi -= 0x2710u;
    }

    CALL_STD(FIELD(uint32_t, (void *)(uintptr_t)vt, 0x28), iface, lo, hi);

    iface = FIELD(uint32_t, self, 0x1ac);
    CALL_STD(vtbl_entry_54c860(iface, 0x20), iface,
             (uint32_t)(uintptr_t)(self + 0x198));

    iface = FIELD(uint32_t, self, 0x1ac);
    last = FIELD(uint32_t, frame, 0x4);
    retval = CALL_STD(vtbl_entry_54c860(iface, 0x1c), iface, last);
    return retval;
}
