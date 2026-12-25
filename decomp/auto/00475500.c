#include "../decomp.h"

/* layout of the new-card badge object, only the fields this code touches */
typedef struct NewBadge {
    uint8_t head[0x24];
    uint32_t mode;      /* 0x24  which animation cycle is running */
    uint32_t state;     /* 0x28 */
    uint32_t reserved;  /* 0x2c */
    uint32_t index;     /* 0x30  current frame or card */
    uint32_t count;     /* 0x34  how many frames or cards there are */
    uint32_t remain;    /* 0x38  frames left on the current picture */
    uint32_t hold;      /* 0x3c  frame count the next picture is held for */
} NewBadge;

/* updates the badge's frame counters for the current mode */
GAME_FN(0x475500, THISCALL, uint32_t, NewBadge_Update, (uint8_t *self_ptr)) {
    NewBadge *self = (NewBadge *)self_ptr;

    if (self->state != 1)
        return self->state - 1;

    if (self->remain != 0) {
        uint32_t left = self->remain - 1;
        self->remain = left;
        if ((int32_t)left <= 0) {
            self->remain = 0;
            return 0;
        }
        self->remain = --left;
        return left;
    }

    self->remain = self->hold;

    uint32_t mode = self->mode;
    switch (mode) {
    case 0: {
        uint32_t index = self->index + 1;
        uint32_t count = self->count;
        self->index = index;
        if (index == count)
            self->index = 0;
        return index;
    }
    case 1:
        self->state = 2;
        return 0;
    case 2: {
        uint32_t index = self->index + 1;
        uint32_t count = self->count;
        self->index = index;
        if ((int32_t)index >= (int32_t)count) {
            self->index = count;
            return count;
        }
        self->index = ++index;
        return index;
    }
    default:
        return mode - 2;
    }
}
