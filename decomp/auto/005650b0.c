#include "../decomp.h"

/* closes the handle stored at +0xc (if any) and clears the flag byte at +4 */
GAME_FN(0x5650b0, THISCALL, void, Thread_CloseEvent, (uint8_t *self)) {
    if (FIELD(uint32_t, self, 0xc) != 0) {
        WIN32(CloseHandle, FIELD(uint32_t, self, 0xc));
        FIELD(uint32_t, self, 0xc) = 0;
    }
    FIELD(uint8_t, self, 4) = 0;
}
