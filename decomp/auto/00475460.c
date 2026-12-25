#include "../types/std.h"

/* what the badge keeps about its animation */
typedef struct NewBadge {
    uint8_t unknown0[0x20];
    uint32_t slot;          /* 0x20  the list of slots this badge belongs to */
    uint32_t size;          /* 0x24 */
    uint8_t unknown28[4];
    uint32_t index;         /* 0x2c */
    uint32_t speed;         /* 0x30 */
    uint32_t frames;        /* 0x34 */
    uint32_t value;         /* 0x38 */
    uint32_t valueEnd;      /* 0x3c */
    uint32_t mode;          /* 0x40 */
    uint8_t unknown44[0x88];
    uint32_t resultSize;    /* 0xcc */
    uint32_t stepPerFrame;  /* 0xd0 */
} NewBadge;

/* stores the animation parameters in the badge, clears the slot's entry, and reads back two values */
GAME_FN(0x475460, THISCALL, uint32_t, NewBadge_SetAnimation,
        (NewBadge *self, uint32_t index, uint32_t frames, uint32_t value,
         uint32_t mode, uint32_t size, uint32_t speed)) {
    uint32_t totalFrames = frames;
    uint32_t list = self->slot;

    self->valueEnd = value;
    self->value = value;
    self->size = size;
    self->frames = frames;
    self->index = index;
    self->speed = speed;
    self->mode = mode;

    uint32_t helper = FIELD(uint32_t, list, 0x50);
    VCALL(helper, 0, &index);

    VCALL(list, 8, index, 0xffffffff);

    *(uint32_t *)(FIELD(uint32_t, list, 0x28) + index * 4) = 0;

    uint32_t item = FIELD(uint32_t, FIELD(uint32_t, list, 0x60), index * 8 + 4);
    VCALL(item, 0x38, &size, &frames);

    self->resultSize = size;
    int32_t stepPerFrame = (int32_t)frames / (int32_t)totalFrames;
    self->stepPerFrame = stepPerFrame;
    return (uint32_t)stepPerFrame;
}
