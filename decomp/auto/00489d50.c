#include "../pictures.h"

/* picks the entry through the pointer's table, then draws it with the method at off */
static uint32_t Select_OptionsEntry(uint8_t *self, uint32_t *slot) {
    uint32_t list = (uint32_t)(uintptr_t)(self + 0xb0);
    uint32_t dir = FIELD(uint32_t, self, 0x100);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dir, 0), 0), dir, slot);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, list, 0), 8), list, *slot, 0xffffffffu);
    FIELD(uint32_t, FIELD(uint32_t, self, 0xd8), *slot * 4) = 0;
    return FIELD(uint32_t, self, 0x110);
}

static void Draw_SelectedEntry(uint8_t *self, uint32_t obj, uint32_t *slot, int32_t value, uint32_t off) {
    uint32_t table = Select_OptionsEntry(self, slot);
    uint32_t vtbl = FIELD(uint32_t, obj, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, off), obj, FIELD(uint32_t, table, *slot * 8 + 4),
              value / 1000, value % 1000, 0, 0, 0);
}

static void Draw_FirstEntry(uint8_t *self, uint32_t obj, int32_t value, uint32_t image) {
    uint32_t vtbl = FIELD(uint32_t, obj, 0);
    uint32_t picture = CALL(ImageList_Get, self + 0xb0, image);
    CALL_THIS(FIELD(uint32_t, vtbl, 0xc), obj, picture, value / 1000, value % 1000, 0, 0, 0);
}

/* message handler: updates several UI entries through virtual calls */
GAME_FN(0x489d50, THISCALL, void, TitleScreen_DrawOptions, (uint8_t *self, uint32_t obj, int32_t count, uint32_t msg)) {
    uint32_t mouse = (uint32_t)Mouse_Object;
    uint32_t mouse_pos[2];
    uint32_t slot;

    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, mouse, 0), 4), mouse, &mouse_pos[1], &mouse_pos[0]);

    if (msg != 0x100) {
        int32_t value = FIELD(int32_t, FIELD(uint32_t, self, 0xb8), 4);
        slot = 0;
        uint32_t table = Select_OptionsEntry(self, &slot);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x18), obj, FIELD(uint32_t, table, slot * 8 + 4),
                  value / 1000, value % 1000, msg, 0, 0, 0);
        return;
    }

    Draw_FirstEntry(self, obj, FIELD(int32_t, FIELD(uint32_t, self, 0xb8), 4), 0);

    int32_t mode = GAME_VAR(int32_t, ADDR(Config_DisplayMode));
    if (mode == 0) {
        Draw_FirstEntry(self, obj, FIELD(int32_t, FIELD(uint32_t, self, 0xb8), 0xc), 1);
    } else if (mode == 0x10 || mode == 0x18 || mode == 0x20) {
        Draw_FirstEntry(self, obj, FIELD(int32_t, FIELD(uint32_t, self, 0xb8), 0x14), 2);
        int32_t entry = mode / 8;
        int32_t value = FIELD(int32_t, FIELD(uint32_t, self, 0xb8), 0xc + entry * 8);
        slot = (uint32_t)(entry + 1);
        Draw_SelectedEntry(self, obj, &slot, value, 0xc);
    }

    slot = (GAME_VAR(uint8_t, 0xa54db4) == 0) + 6;
    Draw_SelectedEntry(self, obj, &slot, FIELD(int32_t, FIELD(uint32_t, self, 0xb8), 4 + slot * 8), 0x4c);

    if (Save_UseForbiddenList != 0) {
        slot = 8;
        Draw_SelectedEntry(self, obj, &slot, FIELD(int32_t, FIELD(uint32_t, self, 0xb8), 0x44), 0x4c);
    }

    if (count >= 2) {
        int32_t entry = count - 2;
        int32_t value = FIELD(int32_t, FIELD(uint32_t, self, 0xb8), 0xc + entry * 8);
        slot = (uint32_t)(entry + 1);
        uint32_t table = Select_OptionsEntry(self, &slot);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x48), obj, FIELD(uint32_t, table, slot * 8 + 4),
                  value / 1000, value % 1000, 0x80, 0, 0, 0);
    }
}
