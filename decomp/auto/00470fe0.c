#include "../types/list_screen.h"

/* how many entries the file list holds, 0 while the list was never filled (16 bytes per entry) */
static int32_t RowAtPointer_EntryCount(ListScreen *self) {
    if (self->names.first == NULL) {
        return 0;
    }
    return (int32_t)(self->names.last - self->names.first) >> 4;
}

/* the row the pointer is on, from the point the mouse call left in the original's frame */
static int32_t RowAtPointer_PointerRow(ListScreen *self, uint8_t *frame) {
    uint32_t y = *(volatile uint32_t *)(frame + 0x10);
    return (int32_t)(y - self->top - 0x4c) / 17;
}

GAME_FN(0x470fe0, THISCALL, int32_t, ListScreen_RowAtPointer, (ListScreen *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    /* ask the mouse where it is; the answer lands in the frame at 0x14 and 0x10 */
    void *mouse = (void *)self->panel.mouse;
    VCALL(mouse, 0x04, frame + 0x14, frame + 0x10);

    uint8_t *scroll_bar = self->scroll;
    int32_t count = RowAtPointer_EntryCount(self);

    int32_t offset = (int32_t)VCALL(scroll_bar, 0x2c);
    int32_t row = RowAtPointer_PointerRow(self, frame) + offset;
    int32_t last_row = count - 1;

    if (row < last_row) {
        offset = (int32_t)VCALL(scroll_bar, 0x2c);
        row = RowAtPointer_PointerRow(self, frame) + offset;
    } else {
        row = RowAtPointer_EntryCount(self) - 1;
    }

    if (row <= 0) {
        return 0;
    }

    count = RowAtPointer_EntryCount(self);
    offset = (int32_t)VCALL(scroll_bar, 0x2c);
    row = RowAtPointer_PointerRow(self, frame) + offset;
    last_row = count - 1;

    if (row < last_row) {
        offset = (int32_t)VCALL(scroll_bar, 0x2c);
        return RowAtPointer_PointerRow(self, frame) + offset;
    }

    if (self->names.first == NULL) {
        return -1;
    }
    return RowAtPointer_EntryCount(self) - 1;
}
