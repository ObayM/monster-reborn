#include "../decomp.h"

/* scalar deleting destructor for an object with a virtual base; releases COM-style members */
GAME_FN(0x491cb0, THISCALL, uint32_t, ScalarDeletingDestructor_491cb0, (uint8_t *self, uint32_t flags))
{
    uint32_t adjusted = (uint32_t)(uintptr_t)self - *(uint32_t *)(self - 4);
    uint8_t *obj = (uint8_t *)(uintptr_t)(adjusted - 0x3c);

    uint32_t vbptr = *(uint32_t *)(uintptr_t)(uint32_t)(uintptr_t)obj;
    uint32_t vbase_off = *(uint32_t *)(uintptr_t)(vbptr + 4);
    *(uint32_t *)(obj + vbase_off) = 0x5dbf94u;

    vbptr = *(uint32_t *)(uintptr_t)(uint32_t)(uintptr_t)obj;
    vbase_off = *(uint32_t *)(uintptr_t)(vbptr + 4);
    *(uint32_t *)(obj + vbase_off - 4) = vbase_off - 0x3c;

    uint32_t p = *(uint32_t *)(obj + 0x1c);
    uint32_t pvt = *(uint32_t *)(uintptr_t)p;
    CALL_STD(*(uint32_t *)(uintptr_t)(pvt + 0x1c), p, 0u);

    uint32_t q;

    q = *(uint32_t *)(obj + 0x18);
    if (q != 0) {
        uint32_t qvt = *(uint32_t *)(uintptr_t)q;
        CALL_STD(*(uint32_t *)(uintptr_t)(qvt + 8), q);
        *(uint32_t *)(obj + 0x18) = 0;
    }

    q = *(uint32_t *)(obj + 0x1c);
    if (q != 0) {
        uint32_t qvt = *(uint32_t *)(uintptr_t)q;
        CALL_STD(*(uint32_t *)(uintptr_t)(qvt + 8), q);
        *(uint32_t *)(obj + 0x1c) = 0;
    }

    q = *(uint32_t *)(obj + 0x20);
    if (q != 0) {
        uint32_t qvt = *(uint32_t *)(uintptr_t)q;
        CALL_STD(*(uint32_t *)(uintptr_t)(qvt + 8), q);
        *(uint32_t *)(obj + 0x20) = 0;
    }

    q = *(uint32_t *)(obj + 0x28);
    if (q != 0) {
        uint32_t qvt = *(uint32_t *)(uintptr_t)q;
        CALL_STD(*(uint32_t *)(uintptr_t)(qvt + 8), q);
        *(uint32_t *)(obj + 0x28) = 0;
    }

    q = *(uint32_t *)(obj + 0x2c);
    if (q != 0) {
        uint32_t qvt = *(uint32_t *)(uintptr_t)q;
        CALL_STD(*(uint32_t *)(uintptr_t)(qvt + 8), q);
        *(uint32_t *)(obj + 0x2c) = 0;
    }

    q = *(uint32_t *)(obj + 0x24);
    if (q != 0) {
        uint32_t qvt = *(uint32_t *)(uintptr_t)q;
        CALL_STD(*(uint32_t *)(uintptr_t)(qvt + 8), q);
        *(uint32_t *)(obj + 0x24) = 0;
    }

    q = *(uint32_t *)(obj + 0x30);
    if (q != 0) {
        uint32_t qvt = *(uint32_t *)(uintptr_t)q;
        CALL_STD(*(uint32_t *)(uintptr_t)(qvt + 8), q);
        *(uint32_t *)(obj + 0x30) = 0;
    }

    *(uint32_t *)(obj + 0x3c) = 0x5dbf58u;

    if (flags & 1u) {
        CALL_CDECL(0x54a2d0, (uint32_t)(uintptr_t)obj);
    }

    return (uint32_t)(uintptr_t)obj;
}
