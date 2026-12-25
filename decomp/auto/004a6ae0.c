#include "../types/direct_input.h"

/* the entry of a COM object's vtable at a byte offset */
static uint32_t Com_Method(void *com, uint32_t slot) {
    return FIELD(uint32_t, *(void **)com, slot);
}

/* creates the COM object, sets the cooperative level, creates a buffer and sets its wave
 * format from format_flags; 7 there means give up on the fancy formats and fall back */
GAME_FN(0x4a6ae0, THISCALL, uint32_t, DirectSound_Init, (DirectSound *self)) {
    CALL(DirectSound_Release, self);
    self->window = CALL(WinApp_GetCurrentWindow);
    if (self->com_ready == 0) {
        return 1;
    }
    if (WIN32(CoCreateInstance, ADDR(Sound_ClsidDirectSound), 0, 7, ADDR(Sound_IidDirectSound), &self->com) != 0) {
        return 2;
    }
    void *com = (void *)(uintptr_t)self->com;
    if (CALL_STD(Com_Method(com, 0x28), com, 0) != 0) {
        return 3;
    }
    if (self->format_flags != 7) {
        com = (void *)(uintptr_t)self->com;
        if (CALL_STD(Com_Method(com, 0x18), com, self->window, 2) == 0) {
            uint32_t desc[5];
            desc[0] = 0x14;
            desc[1] = 1;
            desc[2] = 0;
            desc[3] = 0;
            desc[4] = 0;
            com = (void *)(uintptr_t)self->com;
            if (CALL_STD(Com_Method(com, 0x0c), com, desc, &self->primary, 0) == 0) {
                int32_t flags = self->format_flags;
                uint32_t rate = (uint32_t)((flags >> 2) & 3) + 1; /* the sample rate in units of 11025 */
                uint32_t wfx[5];
                FIELD(uint16_t, wfx, 0) = 1;
                FIELD(uint16_t, wfx, 2) = (uint16_t)((flags & 1) + 1);
                FIELD(uint32_t, wfx, 4) = rate * 11025;
                FIELD(uint32_t, wfx, 8) = rate * 11025 * 4;
                FIELD(uint16_t, wfx, 12) = 4;
                FIELD(uint16_t, wfx, 14) = (uint16_t)((((uint32_t)(flags >> 1)) & 1) * 8 + 8);
                FIELD(uint16_t, wfx, 16) = 0;
                void *buf = (void *)(uintptr_t)self->primary;
                CALL_STD(Com_Method(buf, 0x38), buf, wfx);
                return 0;
            }
        }
        self->format_flags = 7;
    }
    com = (void *)(uintptr_t)self->com;
    if (CALL_STD(Com_Method(com, 0x18), com, self->window, 1) == 0) {
        return 0;
    }
    CALL(DirectSound_Release, self);
    return 4;
}
