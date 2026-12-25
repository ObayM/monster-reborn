#include "../types/tutorial.h"

/* The balloon may close when its text layout says it is done; with option_11 set the second check is skipped. */
GAME_FN(0x48c340, THISCALL, uint32_t, Balloon_IsReady, (Balloon *self)) {
    uint8_t *layout = self->text_layout;
    uint8_t ready = (uint8_t)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, layout, 0), 0x14), layout);

    if (ready != 0 && self->option_11 == 0) {
        ready = (uint8_t)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, layout, 0), 0x18), layout);
        if (ready == 0) {
            return 0;
        }
    }
    return 1;
}
