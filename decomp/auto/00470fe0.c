#include "../decomp.h"

/* how many entries the file list holds, 0 while the list was never filled (16 bytes per entry) */
static int32_t RowAtPointer_EntryCount(uint8_t *self) {
    uint32_t start = FIELD(uint32_t, self, 0xdc8);
    if (start == 0) {
        return 0;
    }
    return ((int32_t)(FIELD(uint32_t, self, 0xdcc) - start)) >> 4;
}

/* the row the pointer is on, from the point the mouse call left in the original's frame */
static int32_t RowAtPointer_PointerRow(uint8_t *self, uint8_t *frame) {
    uint32_t y = *(volatile uint32_t *)(frame + 0x10);
    uint32_t offset_from_list = y - FIELD(uint32_t, self, 0x270) - 0x4c;
    return (int32_t)offset_from_list / 17;
}

GAME_FN(0x470fe0, THISCALL, int32_t, ListScreen_RowAtPointer, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    /* ask the mouse where it is; the answer lands in the frame at 0x14 and 0x10 */
    uint32_t mouse = FIELD(uint32_t, self, 0x9c);
    uint32_t mouse_vtbl = FIELD(uint32_t, (uint8_t *)mouse, 0);
    uint32_t get_position = FIELD(uint32_t, (uint8_t *)mouse_vtbl, 4);

    CALL_THIS(get_position, mouse, (void *)(frame + 0x14), (void *)(frame + 0x10));

    int32_t count = RowAtPointer_EntryCount(self);

    uint8_t *scroll_bar = self + 0xf0;
    uint32_t vtbl = FIELD(uint32_t, scroll_bar, 0);
    uint32_t get_offset = FIELD(uint32_t, (uint8_t *)vtbl, 0x2c);
    int32_t offset = (int32_t)CALL_THIS(get_offset, scroll_bar);

    int32_t row = RowAtPointer_PointerRow(self, frame) + offset;
    int32_t last_row = count - 1;

    if (row < last_row) {
        vtbl = FIELD(uint32_t, scroll_bar, 0);
        get_offset = FIELD(uint32_t, (uint8_t *)vtbl, 0x2c);
        offset = (int32_t)CALL_THIS(get_offset, scroll_bar);
        row = RowAtPointer_PointerRow(self, frame) + offset;
    } else {
        row = RowAtPointer_EntryCount(self) - 1;
    }

    if (row <= 0) {
        return 0;
    }

    count = RowAtPointer_EntryCount(self);

    vtbl = FIELD(uint32_t, scroll_bar, 0);
    get_offset = FIELD(uint32_t, (uint8_t *)vtbl, 0x2c);
    offset = (int32_t)CALL_THIS(get_offset, scroll_bar);

    row = RowAtPointer_PointerRow(self, frame) + offset;
    last_row = count - 1;

    if (row < last_row) {
        vtbl = FIELD(uint32_t, scroll_bar, 0);
        get_offset = FIELD(uint32_t, (uint8_t *)vtbl, 0x2c);
        offset = (int32_t)CALL_THIS(get_offset, scroll_bar);
        return RowAtPointer_PointerRow(self, frame) + offset;
    }

    if (FIELD(uint32_t, self, 0xdc8) == 0) {
        return -1;
    }
    return RowAtPointer_EntryCount(self) - 1;
}
