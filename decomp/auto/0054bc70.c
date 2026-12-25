#include "../types/movie.h"

/* builds a Movie: hooks, surfaces, canvas and file, plus a DirectShow front end when it is available */
GAME_FN(0x54bc70, THISCALL, void *, Movie_Construct, (Movie *self)) {
    self->vtbl = (ADDR(Movie_Vtable) + 0x68);
    CALL(UnderHook_Construct, &self->hook);
    CALL(Surface_Construct, &self->frame);
    CALL(Surface_Construct, &self->frame_32bit);
    CALL(CanvasRef_Construct, (uint8_t *)self + 0x114);
    CALL(GameFile_Construct, (uint8_t *)self + 0x130);

    self->path[0] = ORIG_STACK(uint8_t, 0x0f);
    CALL(WideString_Tidy, self->path, 0);

    self->owns_stream = 0;
    self->holder = NULL;
    self->vtbl = ADDR(Movie_Vtable);
    self->hook.vtbl = ADDR(Movie_HookVtable);
    self->mm_stream = 0;
    self->stream = 0;
    self->video = 0;
    self->ddraw_video = 0;
    self->sample = 0;
    self->audio = 0;

    uint8_t owns = self->owns_stream;
    self->owns_stream = 0;
    if (owns == 0) {
        self->holder = NULL;
    } else {
        MovieStream *old_holder = self->holder;
        self->holder = NULL;
        if (old_holder != NULL) {
            uint32_t vtbl = *(uint32_t *)(uintptr_t)old_holder;
            CALL_THIS(*(uint32_t *)(uintptr_t)vtbl, (void *)(uintptr_t)old_holder, 1);
        }
    }

    uint32_t alloc = CALL(Mem_Alloc, 8);
    uint32_t stream = 0;
    if (alloc != 0) {
        stream = CALL(MovieStream_Construct, (MovieStream *)alloc);
    }
    self->holder = (MovieStream *)stream;
    self->owns_stream = 1;

    FIELD(uint8_t, self, 0x179) = Movie_HasDirectShow;

    uint32_t com = self->holder->com;

    self->unknown_1a0[0] = 0;
    self->saved_time[0] = 0;
    self->mm_stream = com;
    self->opened = 0;
    self->mode_byte = 0;
    self->active = 0;
    self->unknown_174 = 0;
    self->volume = 0;
    self->play_count = 0;
    self->y = 0;
    self->x = 0;
    self->frame_height = 0;
    self->frame_width = 0;
    self->height = 0;
    self->width = 0;
    self->unknown_12e[0] = 0;
    self->stretch = 0;
    self->center = 0;
    self->unknown_1a0[1] = 0;
    self->saved_time[1] = 0;

    return self;
}
