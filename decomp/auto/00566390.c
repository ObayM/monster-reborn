#include "../decomp.h"

/* clears 0x58 vectors of 8-byte entries (byte flag, pointer): releases each flagged entry, then resets end = begin */
GAME_FN(0x566390, THISCALL, void, KeyBindings_Clear, (uint32_t self)) {
    typedef struct KeyBinding { uint8_t used; uint8_t unknown_01[3]; uint32_t handler; } KeyBinding;
    uint8_t *base = (uint8_t *)(uintptr_t)self;

    for (int32_t i = 0; i < 0x58; i++) {
        KeyBinding *begin = FIELD(KeyBinding *, base, 0x4c + i * 0x10);
        KeyBinding *end = FIELD(KeyBinding *, base, 0x50 + i * 0x10);
        for (KeyBinding *entry = begin; entry != end; entry++) {
            if (entry->used != 0)
                CALL(Mem_Free, entry->handler);
        }
        FIELD(uint32_t, base, 0x50 + i * 0x10) = (uint32_t)(uintptr_t)begin;
    }
}
