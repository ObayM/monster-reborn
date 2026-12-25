#include "../types/movie.h"

/* releases the owned COM object and notifies the thread manager */
GAME_FN(0x54bc40, THISCALL, uint32_t, MovieStream_Destruct, (MovieStream *self)) {
    uint32_t com = self->com;
    self->vtbl = ADDR(MovieStream_Vtable);
    if (com != 0) {
        uint32_t interface = *(volatile uint32_t *)(uintptr_t)com;
        CALL_THIS(*(uint32_t *)(uintptr_t)(interface + 8), (void *)(uintptr_t)interface, com);
        self->com = 0;
    }
    return CALL(Com_ReleaseThread);
}
