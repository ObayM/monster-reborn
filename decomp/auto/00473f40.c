#include "../decomp.h"

/* scalar deleting destructor: run destructor then conditionally free */
GAME_FN(0x473f40, THISCALL, uint32_t, NoticeWindow_Delete, (uint32_t self, uint32_t flags)) {
    CALL(NoticeWindow_Destruct, (void *)self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, (void *)self);
    }
    return self;
}
