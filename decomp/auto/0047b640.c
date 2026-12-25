#include "../types/text_layout.h"

/* creates a text box and hands it out as a shared reference that owns it */
GAME_FN(0x47b640, STDCALL, uint32_t, TextLayoutFactory_CreateBox, (SharedRef *ref)) {
    TextBox *box = (TextBox *)CALL(Mem_Alloc, sizeof(TextBox));
    if (box) {
        CALL(TextLayout_Construct, &box->layout);
        CALL(Surface_Construct, &box->surface);
        box->layout.vtbl = ADDR(TextBox_Vtable);
    }
    ref->obj = box;
    ref->vtbl = ADDR(SharedRef_TextLayoutVtable);
    ref->prev = ref;
    ref->next = ref;
    return (uint32_t)ref;
}
