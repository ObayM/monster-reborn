#include "../types/image_list.h"
#include "../types/number_font.h"

/* scalar deleting destructor: resets vtable, releases global refcount, optionally frees object */
GAME_FN(0x413ec0, THISCALL, uint32_t *, NumberFont_Delete, (NumberFont *self, uint32_t flags)) {
    self->vtbl = ADDR(NumberFont_Vtable);
    --NumberFont_Users;
    if (NumberFont_Users == 0 && NumberFont_Pictures != NULL) {
        VCALL(NumberFont_Pictures, IMAGELIST_DELETE, 1);
        NumberFont_Pictures = NULL;
    }

    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t *)self;
}
