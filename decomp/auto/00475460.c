#include "../decomp.h"

/* stores the animation parameters in the badge, clears the slot's entry, and reads back two values */
GAME_FN(0x475460, THISCALL, uint32_t, NewBadge_SetAnimation,
        (void *self, uint32_t index, uint32_t frames, uint32_t value,
         uint32_t mode, uint32_t size, uint32_t speed)) {
    uint32_t list = FIELD(uint32_t, self, 0x20);
    uint32_t totalFrames = frames;

    FIELD(uint32_t, self, 0x3c) = value;
    FIELD(uint32_t, self, 0x38) = value;
    FIELD(uint32_t, self, 0x24) = size;
    FIELD(uint32_t, self, 0x34) = frames;
    FIELD(uint32_t, self, 0x2c) = index;
    FIELD(uint32_t, self, 0x30) = speed;
    FIELD(uint32_t, self, 0x40) = mode;

    uint32_t helper = FIELD(uint32_t, list, 0x50);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, helper, 0), 0), helper, &index);

    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, list, 0), 8), list, index, 0xffffffff);

    FIELD(uint32_t, FIELD(uint32_t, list, 0x28), index * 4) = 0;

    uint32_t item = FIELD(uint32_t, FIELD(uint32_t, list, 0x60), index * 8 + 4);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, item, 0), 0x38), item, &size, &frames);

    FIELD(uint32_t, self, 0xcc) = size;
    int32_t perFrame = (int32_t)frames / (int32_t)totalFrames;
    FIELD(uint32_t, self, 0xd0) = (uint32_t)perFrame;
    return (uint32_t)perFrame;
}
