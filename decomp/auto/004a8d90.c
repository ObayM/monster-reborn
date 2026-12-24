#include "../decomp.h"

/* Handles a message by updating or presenting a set of display rectangles when the subsystem is active. */
GAME_FN(0x4a8d90, THISCALL, void, sub_4a8d90, (uint8_t *self, uint8_t *action, uint32_t unused)) {
    if (action != NULL) {
        uint32_t thread = CALL_CDECL(0x494680);
        if (*(uint8_t *)(thread + 0x80) == 0) {
            if (*(uint8_t *)(self + 0x1e0) != 0) {
                thread = CALL_CDECL(0x494680);
                if (CALL_THIS(0x493d50, thread) != 0) {
                    CALL_THIS(0x4a8d50, self);
                    *(uint8_t *)(self + 0x1e0) = 0;
                    return;
                }
            } else {
                if (CALL_THIS(0x4ac0f0, self + 0x20) != 0) {
                    int32_t count;
                    int32_t i;
                    uint8_t *base;

                    CALL_THIS(0x4a8f00, self);
                    count = *(int32_t *)(action + 0x34);
                    if (count > 0) {
                        base = *(uint8_t **)(action + 0x8);
                        for (i = 0; i != count; i++) {
                            CALL_THIS(0x4a8f80, self, (int32_t *)(base + (uint32_t)i * 0x10));
                        }
                    }
                }
            }
        }
    }
}
