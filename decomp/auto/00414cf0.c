#include "../types/bust_up.h"
#include "../types/surface.h"

/* Plays the summon sounds on their frames and makes the shared 800x600 stage surface on first use */
GAME_FN(0x414cf0, THISCALL, uint32_t, BustUpSummon_Update, (BustUpSummon *self)) {
    if (self->time == 0) {
        CALL(Sound_Play, 0x1000000b, 0);
    }
    self->time += 4;

    SharedRef *slot = &FIELD(SharedRef, Game_Instance, 0x3b0);
    if (slot->obj == NULL) {
        Surface *surface = (Surface *)(uintptr_t)CALL(Surface_MakeNew);
        CALL_THIS(*(uint32_t *)(uintptr_t)(slot->vtbl + 4), slot);
        if (surface != NULL) {
            slot->obj = surface;
            slot->prev = slot;
            slot->next = slot;
        }
        surface = (Surface *)(uintptr_t)slot->obj;
        VCALL(surface, SURFACE_CREATE_CLEARED, 800, 600, 0);
        surface = (Surface *)(uintptr_t)slot->obj;
        surface->keep_pixels = 1;
    }

    uint32_t handle = 0x1000002d + (self->mode != 0 ? 0x37 : 0);
    if (self->time == 96) {
        CALL(Sound_Play, handle, 0);
    }
    int32_t time = self->time;
    if (time > 352 && time < 65536) {
        uint32_t finished = CALL(Audio_IsFinished, handle);
        if ((uint8_t)finished != 0) {
            self->time = 65536;
        }
        return finished;
    }
    return time;
}
