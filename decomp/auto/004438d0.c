#include "../decomp.h"

/* tears down a manager: releases its sub-object and interface pointer, then drains a locked list of objects, destroying each one */
GAME_FN(0x4438d0, THISCALL, uint32_t, sub_4438d0, (uint8_t *self)) {
    uint32_t *sub = (uint32_t *)(self + 8);
    CALL_THIS(((uint32_t *)sub[0])[1], sub);

    uint32_t *obj = FIELD(uint32_t *, self, 4);
    if (obj) {
        CALL_STD(((uint32_t *)obj[0])[0x60 / 4], obj, 0);
        obj = FIELD(uint32_t *, self, 4);
        if (obj) {
            CALL_STD(((uint32_t *)obj[0])[2], obj);
            FIELD(uint32_t, self, 4) = 0;
        }
    }

    uint8_t *cs = self + 0x24;
    CALL(CriticalSection_Enter, cs);

    uint32_t *head = FIELD(uint32_t *, self, 0x1c);
    uint32_t *cur = (uint32_t *)head[0];
    while (cur != head) {
        uint32_t *node = cur;
        cur = (uint32_t *)node[0];
        *(uint32_t *)node[1] = node[0];
        ((uint32_t *)node[0])[1] = node[1];
        uint32_t *inner = node + 2;
        CALL_THIS(((uint32_t *)inner[0])[0], inner, 0);
        CALL(sub_54a2d0, node);
        FIELD(int32_t, self, 0x20) = FIELD(int32_t, self, 0x20) - 1;
    }

    CALL(CriticalSection_Leave, cs);
    return 0;
}
