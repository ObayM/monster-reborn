/* DirectSound object and primary buffer */
#include "../types/audio_reader.h"
#include "../types/direct_input.h"

GAME_EMPTY_INIT(0x4a69b0, DirectSound_StaticInit)

/* runs two initialization/cleanup routines in sequence */
GAME_FN(0x4a69e0, CDECLCALL, uint32_t, DirectSound_StaticInitHolder, (void)) {
    CALL(DirectSound_ConstructHolder);
    return CALL(DirectSound_RegisterHolderExit);
}

/* clears the global sound object and its owned flag */
GAME_FN(0x4a69f0, CDECLCALL, void, DirectSound_ConstructHolder, (void)) {
    DirectSound_Owned = 0;
    DirectSound_Object = 0;
}

/* registers the cleanup routine with the exit registrar */
GAME_FN(0x4a6a00, CDECLCALL, uint32_t, DirectSound_RegisterHolderExit, (void)) {
    return CALL(Exit_Register, AT_DirectSound_DestructHolder);
}

/* one-shot cleanup: releases the COM object through its vtable if the holder owns one */
GAME_FN(0x4a6a10, CDECLCALL, uint32_t, DirectSound_DestructHolder, (void)) {
    if (!(DirectSound_HolderExitGuard & 1)) {
        DirectSound_HolderExitGuard |= 1;
        if (DirectSound_Owned != 0) {
            DirectSound *sound = (DirectSound *)(uintptr_t)DirectSound_Object;
            if (sound != 0) {
                return CALL_THIS(*(uint32_t *)(sound->vtbl + 4), sound, 1);
            }
        }
    }
    return 1;
}

/* constructor: sets the vtable and defaults, inits COM for this thread and registers as a window handler */
GAME_FN(0x4a6a50, THISCALL, uint32_t, DirectSound_Construct, (DirectSound *self)) {
    self->vtbl = ADDR(DirectSound_Vtable);
    self->com = 0;
    self->primary = 0;
    self->com_ready = (uint8_t)(CALL(Com_InitThread) == 0);
    self->format_flags = 7;
    uint32_t error = CALL(DirectSound_Init, self);
    DirectSound_InitError = error;
    if (error == 0) {
        CALL(WindowHandlers_AddForCurrentThread, self);
    }
    return (uint32_t)self;
}

GAME_DELETE(0x4a6aa0, DirectSound_Delete, DirectSound_Destruct)

/* destructor: back to the base vtable, releases COM and this thread, unregisters the window handler */
GAME_FN(0x4a6ac0, THISCALL, uint32_t, DirectSound_Destruct, (DirectSound *self)) {
    self->vtbl = ADDR(DirectSound_Vtable);
    CALL(DirectSound_Release, self);
    CALL(Com_ReleaseThread);
    return CALL(WindowHandlers_RemoveForCurrentThread, self);
}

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
                WaveFormat wave;
                wave.tag = 1;
                wave.channels = (uint16_t)((flags & 1) + 1);
                wave.samples_per_second = rate * 11025;
                wave.bytes_per_second = rate * 11025 * 4;
                wave.block_align = 4;
                wave.bits = (uint16_t)((((uint32_t)(flags >> 1)) & 1) * 8 + 8);
                wave.extra_size = 0;
                void *buf = (void *)(uintptr_t)self->primary;
                CALL_STD(Com_Method(buf, 0x38), buf, &wave);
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

/* stops all sounds, releases the primary buffer and lets go of the IDirectSound COM object */
GAME_FN(0x4a6c60, THISCALL, uint32_t, DirectSound_Release, (DirectSound *self)) {
    CALL(Sound_StopAll);
    if (self->primary) {
        uint32_t *buffer = (uint32_t *)self->primary;
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, buffer, 0), 0x8), buffer);
        self->primary = 0;
    }
    if (self->com) {
        uint32_t *com = (uint32_t *)self->com;
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, com, 0), 0x18), com, self->window, 1);
    }
    if (self->com) {
        uint32_t *com = (uint32_t *)self->com;
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, com, 0), 0x8), com);
        self->com = 0;
    }
    return 0;
}

/* ready when the COM object exists and every sound buffer could be reloaded */
GAME_FN(0x4a6cb0, THISCALL, uint32_t, DirectSound_IsReady, (DirectSound *self)) {
    if (self->com == 0) {
        return 0;
    }
    return CALL(Sound_ReloadAllLost) != 0;
}

/* if the event code is 0x1c and its argument is nonzero, check the owning object */
GAME_FN(0x4a6cd0, THISCALL, uint32_t, DirectSound_OnMessage, (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    if (a2 == 0x1c && a3 != 0)
        CALL(DirectSound_IsReady, self);
    return 0;
}

GAME_EMPTY_INIT(0x4a6cf0, RectList_StaticInit)
