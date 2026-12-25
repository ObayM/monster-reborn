#include "../types/surface.h"

/* destructor: clears this surface's entries in Surface_Registry, releases it, frees the file name and swaps in the Drawable vtable */
GAME_FN(0x4a9db0, THISCALL, void, Surface_Destruct, (Surface *self)) {
    self->vtbl = ADDR(Surface_Vtable);

    uint32_t iter[3];
    uint32_t lower;
    uint32_t erased;
    uint32_t end;
    uint32_t first;

    iter[0] = (uint32_t)(uintptr_t)self;
    iter[2] = (uint32_t)(uintptr_t)self;
    end = CALL(SurfaceSet_UpperBound, &Surface_Registry, &iter[0]);
    first = *(uint32_t *)(uintptr_t)CALL(SurfaceSet_StoreLowerBound, &Surface_Registry, &lower, &iter[0]);
    iter[1] = first;
    while (iter[1] != end) {
        CALL(SurfaceSet_IterNext, &iter[1]);
    }
    CALL(SurfaceSet_EraseRange, &Surface_Registry, &erased, first, end);

    CALL(Surface_Release, self);
    char *text = self->file_name.text;
    if (text != 0) {
        uint8_t users = *(uint8_t *)(uintptr_t)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(uintptr_t)(text - 1) = (uint8_t)(users - 1);
        }
    }
    self->file_name.text = 0;
    self->file_name.length = 0;
    self->file_name.room = 0;
    self->vtbl = ADDR(Drawable_Vtable);
}
