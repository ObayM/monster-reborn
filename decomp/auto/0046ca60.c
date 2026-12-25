#include "../types/trunk_panel.h"

/* Formats a copy count for one of the trunk list's ten lines; the line's label is switched off when the count is zero */
GAME_FN(0x46ca60, THISCALL, uint32_t, TrunkPanel_SetCount, (TrunkPanel *self, uint32_t idx, uint32_t val)) {
    uint32_t outgoing[5];
    String *text = (String *)outgoing;
    uint32_t *val_slot = &outgoing[4];
    uint8_t *frame = (uint8_t *)guest_frame();
    Label *label = &self->copies[idx];

    *val_slot = val;
    /* a slot of the original's own frame that String_Construct is handed */
    *(uint32_t *)(frame + 0x10) = (uint32_t)(uintptr_t)text;
    label->base.active = (val != 0);

    CALL(String_Construct, text, STR(0x5ec404, "%2d"), frame + 0x10);

    uint32_t *words = (uint32_t *)text;
    return CALL(Label_SetNumber, label, words[0], words[1], words[2], words[3], *val_slot);
}
