#include "../types/deck_table.h"
#include "../types/duel_list.h"
#include "../types/game_mouse.h"

/* Trunk scroll bar wheel: turns the value while the pointer is over the card field and nothing is animating */
GAME_FN(0x46e190, THISCALL, uint32_t, TrunkBar_HandleWheel, (ScrollBar *self)) {
    if (DeckTable_CardsMoving != 0)
        return 0;
    DeckTable *table = DeckTable_Current;
    if (table->anim_state != 0)
        return 0;
    if (table->held != 0)
        return 0;

    uint8_t *frame = (uint8_t *)guest_frame();
    GameMouse *mouse = Mouse_Object;
    uint32_t vtbl = *(uint32_t *)mouse;
    CALL_THIS(*(uint32_t *)(vtbl + 4), mouse, frame + 4, frame + 8);
    int32_t x = *(int32_t *)(frame + 4);
    int32_t y = *(int32_t *)(frame + 8);

    if (x > 0xde && x < 0x307 && y > 0x32 && y < 0x22d) {
        mouse = Mouse_Object;
        vtbl = *(uint32_t *)mouse;
        int32_t wheel = (int32_t)CALL_THIS(*(uint32_t *)(vtbl + 0x44), mouse);
        if (wheel < 0) {
            if (self->shown != 0) {
                int32_t value = self->value;
                uint32_t step = (value < self->maximum) ? 1u : 0u;
                self->value = (int32_t)((uint32_t)value + step);
            }
        } else if (wheel > 0) {
            if (self->shown != 0) {
                int32_t value = self->value;
                uint32_t step = (value > self->minimum) ? 1u : 0u;
                self->value = (int32_t)((uint32_t)value - step);
                CALL(ScrollBar_Update, self);
                return 0;
            }
        }
    }
    CALL(ScrollBar_Update, self);
    return 0;
}
