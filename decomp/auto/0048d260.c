#include "../types/tutorial.h"

/* draws the dimming layer once the duel transition is ready, creating its surface on first use */
GAME_FN(0x48d260, THISCALL, void, Spotlight_Draw, (Spotlight *self, uint32_t *drawer)) {
    uint32_t game;
    uint32_t value;
    uint32_t vtbl;

    if (self->shown != 0) {
        uint8_t *transition = (uint8_t *)DuelTransition_Instance;

        if (FIELD(uint8_t, transition, 4) == 1 && FIELD(uint32_t, transition, 0xc) == 0x100) {
            game = (uint32_t)Game_Instance;
            if (FIELD(uint32_t, game, 0x3b4) == 0) {
                uint32_t made = CALL(Surface_MakeNew);

                value = FIELD(uint32_t, game, 0x3b0);
                CALL_THIS(FIELD(uint32_t, value, 4), (void *)(game + 0x3b0));
                if (made != 0) {
                    FIELD(uint32_t, game, 0x3b4) = made;
                    FIELD(uint32_t, game, 0x3bc) = game + 0x3b0;
                    FIELD(uint32_t, game, 0x3b8) = game + 0x3b0;
                }
                value = FIELD(uint32_t, game, 0x3b4);
                vtbl = FIELD(uint32_t, value, 0);
                CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_CREATE_CLEARED), (void *)value, 800, 600, 0);
                value = FIELD(uint32_t, game, 0x3b4);
                FIELD(uint8_t, value, 0x7a) = 1;
            }
            value = FIELD(uint32_t, game, 0x3b4);
            vtbl = *drawer;
            CALL_THIS(FIELD(uint32_t, vtbl, SCREEN_OBJECT_DRAW), (void *)drawer, value, 0, 0, 0, 0, 0);
        }
    }
    self->shown = self->wanted;
}
