#include "../types/movie.h"

/* tears down the object's members and resets its vtable */
GAME_FN(0x54bf10, THISCALL, uint32_t, Movie_Destruct, (Movie *self)) {
    uint32_t result;

    self->vtbl = ADDR(Movie_Vtable);
    self->hook.vtbl = ADDR(Movie_HookVtable);
    CALL(Movie_Close, self);

    if (self->owns_stream != 0 && self->holder != NULL) {
        VCALL(self->holder, MOVIE_DELETE, 1);
    }

    char *text = FIELD(String, self, 0x160).text;
    if (text != NULL) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 2);
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }
    String_Reset(&FIELD(String, self, 0x160));

    CALL(GameFile_Destruct, (uint8_t *)self + 0x130);
    CALL(CanvasRef_Destruct, self->unknown_114);
    CALL(Surface_Destruct, &self->frame_32bit);
    CALL(Surface_Destruct, &self->frame);
    result = CALL(UnderHook_Destruct, self ? &self->hook : NULL);

    self->vtbl = ADDR(MovieBase_Vtable);
    return result;
}
