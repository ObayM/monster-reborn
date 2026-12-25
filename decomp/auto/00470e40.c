#include "../types/font.h"
#include "../types/list_screen.h"
#include "../types/text_layout.h"

/* the locals, with the name that was passed by value above them */
typedef struct MeasureFrame {
    uint8_t unknown_00[8];          /* 0x00 */
    volatile uint32_t width;        /* 0x08 */
    uint32_t height;                /* 0x0c */
    Font font;                      /* 0x10 */
    uint8_t unknown_5c[0x10];       /* 0x5c */
    uint32_t name_alloc;            /* 0x6c */
    volatile uint32_t name_text;    /* 0x70 */
    volatile uint32_t name_length;  /* 0x74 */
} MeasureFrame;
_Static_assert(offsetof(MeasureFrame, name_text) == 0x70, "MeasureFrame.name_text");

/* name[i] the way std::string does it: the text is made unshared before it is looked at */
static uint8_t *CharAt(MeasureFrame *frame, uint32_t *text, uint32_t *length, uint32_t i)
{
    uint32_t count = *length, chars = *text;
    if (count < i)
        return (uint8_t *)ADDR(String_Empty);
    if (!chars)
        return (uint8_t *)ADDR(String_Empty);
    uint8_t users = *(uint8_t *)(chars - 1);
    if (users != 0 && users != 0xff) {
        CALL(String_Reserve, &frame->name_alloc, count, 0);
        *length = frame->name_length;
        *text = chars = frame->name_text;
    }
    if (chars) {
        *(volatile uint8_t *)(chars - 1) = 0xff;
        *length = frame->name_length;
        *text = chars = frame->name_text;
    }
    return (uint8_t *)(chars + i);
}

/* measures the typed file name with the list's text style, one pixel less for every word in it */
GAME_FN(0x470e40, THISCALL, int32_t, ListScreen_MeasureName,
        (ListScreen *self, uint32_t name_alloc, uint32_t name_text, uint32_t name_length, uint32_t name_room)) {
    MeasureFrame *frame = (MeasureFrame *)guest_frame();
    (void)name_alloc; (void)name_text; (void)name_length; (void)name_room;

    TextStyle *style = (TextStyle *)self->style.obj;
    style->font = CALL(Language_AdjustId, 0);
    CALL(TextStyle_SetSize, self->style.obj, 14);
    ((TextStyle *)self->style.obj)->width = 228;

    CALL(Font_Construct, &frame->font);
    uint32_t name = frame->name_text;
    if (!name)
        name = ADDR(String_Empty);
    style = (TextStyle *)self->style.obj;
    VCALL(&self->list_text, 0x24, &frame->font, style, name);
    CALL(Font_Measure, &frame->font, &frame->width, &frame->height);

    uint32_t length = frame->name_length;
    uint32_t words = 0;
    uint8_t after_space = 0;
    if ((int32_t)length > 0) {
        uint32_t text = frame->name_text;
        uint32_t i = 0;
        do {
            if (after_space) {
                if (*CharAt(frame, &text, &length, i) != ' ') {
                    words++;
                    after_space = 0;
                }
            } else if (*CharAt(frame, &text, &length, i) == ' ') {
                after_space = 1;
            }
            i++;
        } while ((int32_t)i < (int32_t)length);
    }

    int32_t width = frame->width - words - 1;
    CALL(Font_Destruct, &frame->font);
    name = frame->name_text;
    if (name) {
        uint8_t users = *(volatile uint8_t *)(name - 1);
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, name - 1);
        else
            *(volatile uint8_t *)(name - 1) = users - 1;
    }
    return width;
}
