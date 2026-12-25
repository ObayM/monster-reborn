#include "../types/asset_list.h"
#include "../types/label.h"

/* draws the number on the label's surface out of the digit strip, unless it already shows it. Cell 10 is for
 * anything that is not a digit. The format string is released */
GAME_FN(0x46fc10, THISCALL, void, Label_SetNumber,
    (Label *self, uint32_t format_alloc, const char *format, int32_t redraw, uint32_t format_room, int32_t value)) {
    if (value == self->unknown_a8) {
        CALL(String_Tidy, (uint32_t)STACK_ARGS(uint32_t, 0), 1);
        return;
    }
    if (redraw != 0) {
        char text[64];
        uint32_t letter = (uint32_t)value;
        int32_t cell[4];
        uint32_t number;
        Surface *surface = &self->surface;
        uint32_t x = 0;
        const char *from;
        uint32_t length;
        char *at;

        self->unknown_a8 = value;
        from = format;
        if (from == 0)
            from = (const char *)ADDR(String_Empty);
        CALL(Sprintf_Format, text, from, value);
        length = 0;
        if (text[0] != 0) {
            const char *next = text + 1;
            char c;
            do {
                c = *next;
                length++;
                next++;
            } while (c != 0);
        }
        VCALL(surface, SURFACE_CREATE_CLEARED, FIELD(uint32_t, self, 0x90) * length, FIELD(uint32_t, self, 0x94), 0);

        if (text[0] != 0) {
            at = text;
            do {
                int32_t digit;
                if (*at == ' ') {
                    digit = -1;
                } else {
                    *(char *)&letter = *at;
                    digit = (int32_t)CALL(Atoi_Wrapper, &letter);
                }
                if (digit == -1)
                    digit = 10;

                uint32_t pictures = Label_Pictures;
                uint32_t width = FIELD(uint32_t, self, 0x90);
                cell[1] = 0;
                cell[0] = (int32_t)(width * (uint32_t)digit);
                cell[2] = (int32_t)((uint32_t)(digit + 1) * width);
                cell[3] = FIELD(int32_t, self, 0x94);
                number = FIELD(uint32_t, self, 0x98);
                VCALL(FIELD(uint32_t, pictures, 0x50), 0, &number);
                VCALL(pictures, ASSETLIST_USE, number, 0xffffffff);
                FIELD(uint32_t, FIELD(uint32_t, pictures, 0x28), number * 4) = 0;
                CALL(Surface_BlitConvert, surface,
                     FIELD(uint32_t, FIELD(uint32_t, pictures, 0x60), number * 8 + 4), x, 0, cell, 0, 0);
                x += FIELD(uint32_t, self, 0x90);
                at++;
            } while (*at != 0);
        }
        surface->keep_pixels = 1;
        VCALL(surface, SURFACE_SET_KEY_FROM_PIXEL, 0, 0);
    }
    if (format != 0) {
        uint8_t users = FIELD(uint8_t, format, -1);
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, format - 1);
        else
            FIELD(uint8_t, format, -1) = (uint8_t)(users - 1);
    }
}
