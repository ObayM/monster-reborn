#include "../decomp.h"

/* tears down the object's subobjects and releases the two reference-counted buffers */
GAME_FN(0x447880, THISCALL, void, sub_447880, (uint8_t *self)) {
    CALL(sub_547880, (void *)(self + 0x8fc));
    CALL(sub_4a6680, (void *)(self + 0x6e8));
    CALL(sub_566300, (void *)(self + 0x11c));

    *(uint32_t *)(self + 0x40) = 0x5da90c;
    CALL(StrPair_Destroy, (void *)(self + 0xc0));
    CALL(sub_4a9db0, (void *)(self + 0x40));

    {
        uint32_t value = *(uint32_t *)(self + 0x34);
        CALL(sub_54a2d0, value);
    }
    *(uint32_t *)(self + 0x34) = 0;
    *(uint32_t *)(self + 0x38) = 0;
    *(uint32_t *)(self + 0x3c) = 0;

    {
        uint32_t ptr = *(uint32_t *)(self + 0x1c);
        if (ptr != 0) {
            uint8_t *header = (uint8_t *)(ptr - 1);
            uint8_t refcount = *header;
            if (refcount == 0 || refcount == 0xff) {
                CALL(sub_54a2d0, (uint32_t)header);
            } else {
                *header = (uint8_t)(refcount - 1);
            }
        }
    }
    *(uint32_t *)(self + 0x1c) = 0;
    *(uint32_t *)(self + 0x20) = 0;
    *(uint32_t *)(self + 0x24) = 0;
}
