#include "../types/popup.h"

/* destructor: drops the button's mouse link and lets go of the shared picture list */
GAME_FN(0x43e4f0, THISCALL, void, DialogButton_Destruct, (DialogButton *self)) {
    SharedRef *ref = &self->control.game;

    self->control.vtbl = ADDR(DialogButton_Vtable);
    if (--DialogButton_PictureRefs == 0) {
        uint32_t pictures = DialogButton_Pictures;
        if (pictures != 0) {
            VCALL((void *)(uintptr_t)pictures, IMAGELIST_DELETE, 1);
            DialogButton_Pictures = 0;
        }
    }

    self->control.vtbl = ADDR(Control_Vtable);
    ref->vtbl = ADDR(MouseRef_Vtable);

    if (ref->next != NULL) {
        if (ref->next == ref) {
            void *obj = ref->obj;
            if (obj != NULL)
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x24), obj, 1);
        } else {
            /* aligned(1): the links are re-read even if the first store clips them */
            typedef uint32_t __attribute__((may_alias, aligned(1))) link_t;
            FIELD(link_t, ref->next, 0xc) = FIELD(link_t, ref, 0xc);
            FIELD(link_t, FIELD(link_t, ref, 0xc), 0x8) = FIELD(link_t, ref, 0x8);
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);
}
