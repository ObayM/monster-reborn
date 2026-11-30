#include "../decomp.h"

/* checks whether the object in slot (param_3 [+ param_2]) of a 0x460-byte entry has field 0x14 == 0x100; upper EAX bits are preserved as in the original */
GAME_FN(0x41cfc0, CDECLCALL, uint32_t, sub_41cfc0, (uint32_t idx, uint32_t kind, uint32_t slot)) {
    uint32_t base = idx * 0x460 + GAME_VAR(uint32_t, 0x5f300c);
    uint32_t obj;
    if (kind == 0xb) {
        uint32_t begin = FIELD(uint32_t, base, 4);
        if (begin == 0)
            return base & 0xffffff00u;
        uint32_t count = (uint32_t)((int32_t)(FIELD(uint32_t, base, 8) - begin) >> 4);
        if (slot >= count)
            return slot & 0xffffff00u;
        obj = FIELD(uint32_t, begin + (slot << 4), 4);
        if (obj == 0)
            return 0;
    } else {
        uint32_t i = slot + kind;
        if ((int32_t)i >= 0x10)
            return base & 0xffffff00u;
        obj = FIELD(uint32_t, base + (i << 4), 0x14);
        if (obj == 0)
            return 0;
    }
    return (obj & 0xffffff00u) | (FIELD(uint32_t, obj, 0x14) == 0x100 ? 1u : 0u);
}
