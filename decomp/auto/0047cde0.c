#include "../types/card_album.h"

/* runs the destructor, then frees the object when the deleting destructor asks for it */
GAME_FN(0x47cde0, THISCALL, uint32_t, AlbumCardInfo_Delete, (AlbumCardInfo *self, uint32_t flags))
{
    CALL(AlbumCardInfo_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)(uintptr_t)self;
}
