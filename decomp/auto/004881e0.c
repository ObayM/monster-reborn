#include "../decomp.h"

/* hit-tests a UI entry and invokes the entry's handler */
typedef struct DialogBox DialogBox;
struct DialogBox {
    uint8_t pad0[0x1c];  /* 0x00 */
    int32_t f1c;         /* 0x1c */
    int32_t f20;         /* 0x20 */
    uint8_t pad24[0x0c]; /* 0x24 */
    int32_t f30;         /* 0x30 */
    uint8_t pad34[0x28]; /* 0x34 */
    uint32_t f5c;        /* 0x5c */
    uint8_t pad60[0x04]; /* 0x60 */
    uint32_t f64;        /* 0x64 */
    uint8_t pad68[0x1c]; /* 0x68 */
    uint32_t f84;        /* 0x84 */
    uint8_t pad88[0x24]; /* 0x88 */
    uint32_t fac;        /* 0xac */
    uint8_t padb0[0x0c]; /* 0xb0 */
    uint32_t fbc;        /* 0xbc */
};
_Static_assert(offsetof(DialogBox, f1c) == 0x1c, "f1c");
_Static_assert(offsetof(DialogBox, f20) == 0x20, "f20");
_Static_assert(offsetof(DialogBox, f30) == 0x30, "f30");
_Static_assert(offsetof(DialogBox, f5c) == 0x5c, "f5c");
_Static_assert(offsetof(DialogBox, f64) == 0x64, "f64");
_Static_assert(offsetof(DialogBox, f84) == 0x84, "f84");
_Static_assert(offsetof(DialogBox, fac) == 0xac, "fac");
_Static_assert(offsetof(DialogBox, fbc) == 0xbc, "fbc");

GAME_FN(0x4881e0, THISCALL, int32_t, Dialog_HitTest, (DialogBox *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *index_slot = (uint32_t *)(frame + 0x10);
    uint32_t *mouse_y_slot = (uint32_t *)(frame + 0x14);
    uint32_t *split_slot = (uint32_t *)(frame + 0x18);
    uint32_t *mouse_x_slot = (uint32_t *)(frame + 0x1c);
    uint32_t *item_width_slot = (uint32_t *)(frame + 0x20);
    uint32_t *item_height_slot = (uint32_t *)(frame + 0x24);

    uint32_t mouse = (uint32_t)Mouse_Object;
    uint32_t mouse_vtbl = *(uint32_t *)(uintptr_t)mouse;
    CALL_THIS(*(uint32_t *)(uintptr_t)(mouse_vtbl + 4), mouse,
              (uint32_t)(uintptr_t)mouse_x_slot,
              (uint32_t)(uintptr_t)mouse_y_slot);

    int32_t span = self->f30;
    int32_t center_y = self->f20;
    int32_t half_span = span / 2;
    int32_t top = (int32_t)((uint32_t)center_y - (uint32_t)half_span);
    *index_slot = 0;
    *split_slot = (uint32_t)((uint32_t)span + (uint32_t)top);

    uint32_t list = self->fac;
    uint32_t list_vtbl = *(uint32_t *)(uintptr_t)list;
    CALL_THIS(*(uint32_t *)(uintptr_t)list_vtbl, list,
              (uint32_t)(uintptr_t)index_slot);

    uint32_t helper = (uint32_t)(uintptr_t)((uint8_t *)self + 0x5c);
    uint32_t helper_vtbl = self->f5c;
    CALL_THIS(*(uint32_t *)(uintptr_t)(helper_vtbl + 8), helper,
              *index_slot, 0xffffffffu);

    *(uint32_t *)(uintptr_t)(self->f84 + *index_slot * 4u) = 0;

    uint32_t items = self->fbc;
    uint32_t item = *(uint32_t *)(uintptr_t)(items + *index_slot * 8u + 4u);
    uint32_t item_vtbl = *(uint32_t *)(uintptr_t)item;
    CALL_THIS(*(uint32_t *)(uintptr_t)(item_vtbl + 0x38), item,
              (uint32_t)(uintptr_t)item_width_slot,
              (uint32_t)(uintptr_t)item_height_slot);

    int32_t half_width = (int32_t)*item_width_slot / 2;
    int32_t left = (int32_t)(self->f1c - (uint32_t)half_width);

    if ((int32_t)*mouse_y_slot < (int32_t)*split_slot) {
        uint32_t entry_data = self->f64;
        *index_slot = 0;
        int32_t coord = *(int32_t *)(uintptr_t)(entry_data + 4);

        list = self->fac;
        list_vtbl = *(uint32_t *)(uintptr_t)list;
        CALL_THIS(*(uint32_t *)(uintptr_t)list_vtbl, list,
                  (uint32_t)(uintptr_t)index_slot);

        helper_vtbl = self->f5c;
        CALL_THIS(*(uint32_t *)(uintptr_t)(helper_vtbl + 8), helper,
                  *index_slot, 0xffffffffu);

        *(uint32_t *)(uintptr_t)(self->f84 + *index_slot * 4u) = 0;

        items = self->fbc;
        item = *(uint32_t *)(uintptr_t)(items + *index_slot * 8u + 4u);

        int32_t remainder = coord % 1000;
        int32_t y = (int32_t)((uint32_t)remainder - (uint32_t)top + *mouse_y_slot);
        int32_t x = (int32_t)(*mouse_x_slot - (uint32_t)left);

        item_vtbl = *(uint32_t *)(uintptr_t)item;
        uint32_t result = CALL_THIS(*(uint32_t *)(uintptr_t)(item_vtbl + 0x6c), item,
                                    (uint32_t)x, (uint32_t)y);
        return (result != 0) ? 1 : 0;
    } else {
        uint32_t entry_data = self->f64;
        list = self->fac;
        *index_slot = 1;
        int32_t coord = *(int32_t *)(uintptr_t)(entry_data + 0xc);
        list_vtbl = *(uint32_t *)(uintptr_t)list;

        CALL_THIS(*(uint32_t *)(uintptr_t)list_vtbl, list,
                  (uint32_t)(uintptr_t)index_slot);

        helper_vtbl = self->f5c;
        CALL_THIS(*(uint32_t *)(uintptr_t)(helper_vtbl + 8), helper,
                  *index_slot, 0xffffffffu);

        *(uint32_t *)(uintptr_t)(self->f84 + *index_slot * 4u) = 0;

        items = self->fbc;
        item = *(uint32_t *)(uintptr_t)(items + *index_slot * 8u + 4u);

        int32_t y = (int32_t)((uint32_t)coord - *split_slot + *mouse_y_slot);
        int32_t x = (int32_t)(*mouse_x_slot - (uint32_t)left);

        item_vtbl = *(uint32_t *)(uintptr_t)item;
        uint32_t result = CALL_THIS(*(uint32_t *)(uintptr_t)(item_vtbl + 0x6c), item,
                                    (uint32_t)x, (uint32_t)y);
        return (result != 0) ? 1 : 0;
    }
}
