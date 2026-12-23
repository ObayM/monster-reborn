#include "../decomp.h"

/* links a node into the bucket's free list, or zeroes the output node when unavailable */
GAME_FN(0x471200, THISCALL, uint32_t, sub_471200, (uint8_t *self, uint32_t *param_2)) {
    uint32_t r = CALL_THIS(0x471160, self);
    if (r != 0) {
        param_2[1] = 0;
        param_2[3] = 0;
        param_2[2] = 0;
        param_2[0] = 0x5db8e8;
        return (uint32_t)param_2;
    }

    int32_t val = (int32_t)CALL_THIS(0x470fe0, self);
    uint32_t start = FIELD(uint32_t, self, 0xdc8);
    int32_t count;
    if (start == 0) {
        count = 0;
    } else {
        uint32_t diff = FIELD(uint32_t, self, 0xdcc) - start;
        count = ((int32_t)diff) >> 4;
    }

    if (count <= val) {
        param_2[1] = 0;
        param_2[3] = 0;
        param_2[2] = 0;
        param_2[0] = 0x5db8e8;
        return (uint32_t)param_2;
    }

    uint8_t *elem = (uint8_t *)(start + ((uint32_t)val << 4));
    param_2[0] = 0x5db8e8;

    if (FIELD(uint32_t, elem, 0x8) != 0) {
        param_2[2] = (uint32_t)elem;
        param_2[3] = FIELD(uint32_t, elem, 0xc);
        uint32_t next = FIELD(uint32_t, elem, 0xc);
        FIELD(uint32_t, (uint8_t *)next, 0x8) = (uint32_t)param_2;
        FIELD(uint32_t, elem, 0xc) = (uint32_t)param_2;
        param_2[1] = FIELD(uint32_t, elem, 0x4);
    } else {
        param_2[2] = 0;
        param_2[3] = 0;
        param_2[1] = FIELD(uint32_t, elem, 0x4);
    }

    return (uint32_t)param_2;
}
