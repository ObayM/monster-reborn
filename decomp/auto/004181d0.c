#include "../types/bust_up.h"
#include "../types/surface.h"

/* if no handler is active, gets the transition's 800x600 surface ready, draws the frame onto it,
 * starts the wipe and calls the next scene */
GAME_FN(0x4181d0, THISCALL, void, BustUpScreen_Draw, (uint32_t self, uint32_t arg)) {
    uint32_t entry, transition, slot, object, created;

    CALL(ScreenObject_UpdateAll, 3);
    CALL(ScreenObject_DrawAll, arg, 3);

    entry = FIELD(uint32_t, self, 0x18);
    if (entry != FIELD(uint32_t, self, 0x1c)) {
        do {
            uint32_t handler = FIELD(uint32_t, entry, 4);
            uint32_t vtable = FIELD(uint32_t, handler, 0);
            if ((CALL_THIS(FIELD(uint32_t, vtable, BUSTUP_IS_ACTIVE), handler) & 0xff) != 0)
                return;
            entry += 0x10;
        } while (entry != FIELD(uint32_t, self, 0x1c));
    }

    transition = FIELD(uint32_t, self, 0xc) + 0x38c;
    if (FIELD(uint32_t, transition, 0x18) == 0) {
        slot = transition + 0x14;
        created = CALL(Surface_MakeNew);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, slot, 0), 4), slot);
        if (created != 0) {
            FIELD(uint32_t, slot, 4) = created;
            FIELD(uint32_t, slot, 0xc) = slot;
            FIELD(uint32_t, slot, 8) = slot;
        }
        object = FIELD(uint32_t, transition, 0x18);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, object, 0), 0x68), object, 0x320, 0x258, 0);
        FIELD(uint8_t, FIELD(uint32_t, transition, 0x18), 0x7a) = 1;
    }

    object = FIELD(uint32_t, transition, 0x18);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, object, 0), SURFACE_DRAW), object, arg, 0, 0, 0, 0, 0);

    CALL(Transition_Start, FIELD(uint32_t, self, 0xc) + 0x38c, 0x4b, 0x10, 0, 0x100);

    object = FIELD(uint32_t, self, 4);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, object, 0), 0), object, BustUpScreen_NextScene);
}
