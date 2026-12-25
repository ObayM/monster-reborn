#include "../pictures.h"
#include "../pixels.h"
#include "../types/surface.h"

/* std::string's assignment: shares the other one's text when it can, else copies it */
static void string_assign(String *to, String *from)
{
    uint32_t count = from->length, npos = String_NoPosition;
    if (npos < count) count = npos;
    if (to == from) {
        CALL(String_Erase, to, count, npos);
        CALL(String_Erase, to, 0, 0);
        return;
    }
    if (count && count == from->length) {
        char *text = from->text ? from->text : (char *)ADDR(String_Empty);
        if ((uint8_t)text[-1] < 0xfe) {
            CALL(String_Tidy, to, 1);
            text = from->text ? from->text : (char *)ADDR(String_Empty);
            to->text = text;
            to->length = from->length;
            to->room = from->room;
            text[-1]++;
            return;
        }
    }
    if ((uint8_t)CALL(String_Reserve, to, count, 1)) {
        const char *text = from->text ? from->text : (char *)ADDR(String_Empty);
        char *room = to->text;
        for (uint32_t i = 0; i < count; i++) room[i] = text[i];
        CALL(String_SetLength, to, count);
    }
}

/* Gets a surface's memory and picture back after a mode change or loss. */
GAME_FN(0x4a9fd0, THISCALL, uint32_t, Surface_Restore, (Surface *self))
{
    uint32_t format = self->format;
    uint32_t result = 0;
    if (format == PIXELS_NONE) return 0;
    uint32_t ddraw = self->ddraw;
    if (!ddraw || !CALL_STD(VIRTUAL(ddraw, 0x60), ddraw)) {
        uint32_t screen = FIELD(uint32_t, CALL(ThreadTable_GetDisplay), 0x94);
        switch (screen) {
        case PIXELS_PALETTE:
            if (format == PIXELS_PALETTE) {
                if (self->direct_to_screen) return 0;
            } else if (format == PIXELS_555 || format == PIXELS_ALPHA555) {
                return 0;
            }
            break;
        case PIXELS_565:
            if (format == PIXELS_565 || format == PIXELS_ALPHA565) return 0;
            break;
        case PIXELS_555:
            if (self->palette_picture && (uint8_t)VCALL(self, SURFACE_HAS_FILE)) break;
            if (format == PIXELS_555 || format == PIXELS_ALPHA555) return 0;
            break;
        case PIXELS_RGB24:
        case PIXELS_BGR24:
        case PIXELS_RGB32:
        case PIXELS_BGR32:
            if (format == screen || format == PIXELS_RGBA32) return 0;
            break;
        default:
            return 0;
        }
    }
    if (self->keep_pixels) {
        uint32_t made = 0;
        if (self->width && self->height) {
            uint8_t *box = (uint8_t *)guest_frame() + 0x2c;   /* gets into a list ordered by address */
            CALL(Surface_Construct, box);
            uint32_t keyed = VCALL(self, SURFACE_HAS_ALPHA);
            CALL(Surface_CreateCleared, box, self->width, self->height, keyed);
            made = CALL(Surface_BlitConvert, box, self, 0, 0, 0, 0, 0);
            if (!made) {
                VCALL(self, SURFACE_CREATE, self->width, self->height, self->has_alpha, self->direct_to_screen);
                made = CALL(Surface_BlitConvert, self, box, 0, 0, 0, 0, 0);
            }
            CALL(Surface_Destruct, box);
        }
        if (!made) {
            CALL(Surface_SetFillColor, self, self->fill_rgb);
            CALL(Surface_ApplyKeyColor, self);
            return 0;
        }
    }
    if ((uint8_t)VCALL(self, SURFACE_HAS_FILE)) {
        String *name = &self->file_name;
        String text;
        text.alloc = ORIG_STACK(uint8_t, 0x27);
        String_Reset(&text);
        string_assign(&text, name);
        uint32_t load_option = self->load_option;
        uint32_t copy[4];
        CALL(String_CopyConstruct, copy, &text);
        result = VCALL(self, SURFACE_LOAD, copy[0], copy[1], copy[2], copy[3], load_option);
        string_assign(name, &text);
        Text_Release(text.text);
    } else if (self->width && self->height) {
        VCALL(self, SURFACE_CREATE, self->width, self->height, self->has_alpha, self->direct_to_screen);
    }
    CALL(Surface_SetFillColor, self, self->fill_rgb);
    CALL(Surface_ApplyKeyColor, self);
    return result | VCALL(self, SURFACE_ON_RESTORE);
}
