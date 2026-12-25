#include "../pictures.h"
#include "../types/text_layout.h"
#include "../types/tutorial.h"

/* a SharedRef with its links as numbers */
typedef struct {
    uint32_t vtbl;
    uint32_t obj;       /* the TextStyle */
    uint32_t next;
    uint32_t prev;
} StyleRef;

/* Shows the balloon at x, y with the given text, laid out to fit the picture it picks. */
GAME_FN(0x48c3a0, THISCALL, void, Balloon_Show,
        (Balloon *self, uint32_t x, uint32_t y, uint32_t text, uint32_t unknown_c0, uint32_t option)) {
    self->option_11 = option;
    self->active = 1;
    self->x = x;
    self->y = y;
    self->unknown_c0 = unknown_c0;

    void *loader = self->pictures.list.ref.obj;
    option = 0;     /* now the number of the picture */
    VCALL(loader, 0, &option);
    VCALL(&self->pictures, 8, option, -1);
    FIELD(uint32_t *, &self->pictures, 0x28)[option] = 0;
    uint32_t image = FIELD(uint32_t *, &self->pictures, 0x60)[option * 2 + 1];
    PICTURE_SIZE(image, &x, &y);

    volatile StyleRef style;    /* read again from memory every time */
    CALL(TextLayout_CreateStyle, &style);
    CALL(TextStyle_SetText, style.obj, text);
    TextStyle *s = (TextStyle *)style.obj;
    s->font = CALL(Language_AdjustId, 1);
    CALL(TextStyle_SetSize, style.obj, 0x18);
    s = (TextStyle *)style.obj;
    s->color = 0x80808;
    int32_t width = x;
    s = (TextStyle *)style.obj;
    s->width = width - 0x40;
    s = (TextStyle *)style.obj;
    VCALL(self->text_layout, TEXTLAYOUT_SET_STYLE, s);
    VCALL(self->text_layout, TEXTLAYOUT_ARRANGE_ROWS);

    style.vtbl = ADDR(TextLayoutRef_BaseVtable) + 0x28;
    uint32_t next = style.next;
    if (next) {
        if (next == (uint32_t)&style) {
            uint32_t obj = style.obj;
            if (obj)
                VCALL(obj, 0, 1);
        } else {
            FIELD(uint32_t, next, 0xc) = style.prev;
            uint32_t prev = style.prev;
            FIELD(uint32_t, prev, 8) = style.next;
        }
    }
}
