#include "../types/game_file.h"

/* closes the open file (if any) and clears the handle; returns the close call's result, or 0 */
GAME_FN(0x5428b0, THISCALL, uint32_t, GameFile_CloseHandle, (GameFile *self)) {
    if (self->handle == 0) {
        return 0;
    }
    uint32_t result = CALL(Crt_FClose, self->handle);
    self->handle = 0;
    return result;
}
