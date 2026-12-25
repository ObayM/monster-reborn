#include "../types/screen.h"

/* scalar deleting destructor */
GAME_FN(0x484820, THISCALL, void *, TitleScreen_Delete, (TitleScreen *self, uint32_t flags)) {
    CALL(TitleScreen_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
