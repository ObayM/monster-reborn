#include "../pictures.h"
#include "../types/screen_object.h"

/* the spark animation around an Exodia piece: where it sits, how far it has got, and the duel object it belongs to */
struct ExodiaSpark {
    ScreenObject base;      /* 0x00 */
    uint32_t tick;          /* 0x10  the frame of the animation being shown */
    uint32_t x;             /* 0x14 */
    uint32_t y;             /* 0x18 */
    void *state;            /* 0x1c */
};

/* what the animation calls pass back and forth on the stack: a slot index, the picture's size,
 * then the piece of the picture strip to show */
struct SparkJob {
    uint32_t index;         /* 0x00 */
    uint32_t width;         /* 0x04 */
    uint32_t height;        /* 0x08 */
    uint32_t left;          /* 0x0c */
    uint32_t top;           /* 0x10 */
    uint32_t right;         /* 0x14 */
    uint32_t bottom;        /* 0x18 */
};

/* hands the job to the state's queue, then clears the table entry for the slot it got back */
static uint32_t Spark_Submit(void *state, struct SparkJob *job) {
    VCALL(FIELD(void *, state, 0x50), 0, job);
    uint32_t slot = job->index;
    VCALL(state, 8, slot, 0xffffffffu);
    slot = job->index;
    ((uint32_t *)FIELD(void *, state, 0x28))[slot] = 0;
    return job->index;
}

/* shows the current frame of the spark's picture strip at its position, then steps the counter;
 * the spark switches itself off once the last frame has been shown */
GAME_FN(0x453a50, THISCALL, uint32_t, ExodiaSpark_Draw, (struct ExodiaSpark *self, void *param)) {
    struct SparkJob *job = (struct SparkJob *)((uint8_t *)guest_frame() + 0x10); /* local 7-dword struct at original esp+0x10 */
    void *state = self->state;
    job->index = 1;
    uint32_t frames = FIELD(uint32_t, FIELD(void *, state, 8), 0xc);
    uint32_t slot = Spark_Submit(state, job);

    void *picture = ((void **)FIELD(void *, state, 0x60))[slot * 2 + 1];
    VCALL(picture, 0x38, &job->width, &job->height);

    uint32_t tick = self->tick;
    int32_t frame_width = (int32_t)job->width / (int32_t)frames;

    state = self->state;
    job->top = 0;
    job->index = 1;
    job->width = (uint32_t)frame_width;
    job->bottom = job->height;
    job->left = tick * (uint32_t)frame_width;
    job->right = (tick + 1) * (uint32_t)frame_width;
    Spark_Submit(state, job);

    uint32_t y = self->y - job->height;
    uint32_t x = self->x - (uint32_t)((int32_t)job->width / 2);
    picture = ((void **)FIELD(void *, state, 0x60))[job->index * 2 + 1];
    VCALL(param, 8, picture, x, y, &job->left, 0, 0);

    uint32_t next = self->tick + 1;
    self->tick = next;
    self->base.active = (int32_t)next < (int32_t)frames;
    return next;
}
