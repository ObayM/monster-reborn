#include "../types/popup.h"
#include "../types/text_layout.h"

/* loads the dialog pictures, sets the text and sizes the window */
GAME_FN(0x487e70, THISCALL, void, Dialog_LoadText, (Dialog *self, uint32_t text, uint32_t tall)) {
    self->popup.x = GAME_VAR(int32_t, 0x5db570);
    self->popup.y = 300;

    Layout *pictures = &self->pictures;
    String file, directory, path;
    uint8_t file_allocator, directory_allocator;
    uint32_t file_string = CALL(String_Construct, &file, STR(0x5ec7bc, "duel/dialog/dialog.txt"), &file_allocator);
    uint32_t directory_string = CALL(String_Construct, &directory, STR(0x5eb5e0, "Mege/y/"), &directory_allocator);
    CALL(String_Concat, &path, directory_string, file_string);
    VCALL(pictures, 0, FIELD(uint32_t, &path, 0), path.text, path.length, path.room);
    CALL(String_Tidy, &directory, 1);
    CALL(String_Tidy, &file, 1);

    FIELD(uint32_t, self, 0x44) = tall;     /* unknown_44, written as 32 bits */
    /* a small number is a dialog text's index; the size is written over the arguments later */
    uint32_t body = text;
    if (!(body & 0xfffe0000))
        body = CALL(Dialog_Text, body);
    VCALL(self, POPUP_SET_SIZE, 0, 0);

    uint32_t length = 0;
    while (((const char *)body)[length])
        length++;
    CALL(String_AssignN, &self->text, body, length);
    length = 0;
    while (((const char *)STR(0x5ebe8c, "<HR>"))[length])
        length++;
    CALL(String_AppendN, &self->text, STR(0x5ebe8c, "<HR>"), length);

    SharedRef style;
    CALL(TextLayout_CreateStyle, &style);
    CALL(TextStyle_SetText, style.obj, String_Text(&self->text));
    TextStyle *object = style.obj;
    object->font = CALL(Language_AdjustId, 1);
    ((TextStyle *)style.obj)->width = self->popup.width - 8;
    ((TextStyle *)style.obj)->bold = 1;
    CALL(TextStyle_SetSize, style.obj, 18);
    void *layout = (uint8_t *)self + 0x48;   /* text_style, which the header struct puts at 0x45 */
    ((TextStyle *)style.obj)->min_line_height = 8;
    VCALL(layout, TEXTLAYOUT_SET_STYLE, style.obj);
    VCALL(layout, TEXTLAYOUT_ARRANGE_ROWS);
    uint32_t surface = VCALL(layout, 8);
    VCALL(surface, SURFACE_GET_SIZE, &text, &tall);
    VCALL(self, POPUP_SET_SIZE, text, tall + 12);

    style.vtbl = ADDR(TextLayoutRef_BaseVtable) + 0x28;
    if (style.next) {
        if (style.next == &style) {
            if (style.obj)
                VCALL(style.obj, 0, 1);
        } else {
            /* aligned(1): the links are re-read even if the first store clips them */
            typedef uint32_t __attribute__((may_alias, aligned(1))) link_t;
            FIELD(link_t, style.next, 0xc) = (uint32_t)style.prev;
            FIELD(link_t, style.prev, 8) = (uint32_t)style.next;
        }
    }
    self->popup.fade = 0x100;
}
