#include "../decomp.h"

/* Moves the pointer to the button after the pointed-at one, wrapping around, or resets the first button's picture selection. */
static uint32_t Read32(uint32_t address) { return *(uint32_t *)address; }
static void Write32(uint32_t address, uint32_t value) { *(uint32_t *)address = value; }
static uint8_t Read8(uint32_t address) { return *(uint8_t *)address; }

GAME_FN(0x461610, THISCALL, void, Panel_PointAtNextButton, (uint32_t self))
{
    uint32_t slots = Read32(self + 0xe0);
    if (slots == 0)
        return;
    if (((Read32(self + 0xe4) - slots) & 0xfffffff0u) == 0)
        return;
    uint32_t slots_end = Read32(self + 0xe4);
    uint32_t slot = slots;

    while (slot != slots_end) {
        uint32_t button = Read32(Read32(slot + 4));
        if (Read8(button + 0xbc) != 0) {
            uint32_t next_slot = slot + 0x10;
            if (next_slot == slots_end) {
                uint32_t first_button = Read32(Read32(slots + 4));
                uint32_t width, height;
                uint32_t surface = CALL(ImageList_Get, first_button + 0x10, 0);
                uint32_t vtbl = Read32(surface);
                CALL_THIS(Read32(vtbl + 0x38), surface, (uint32_t)&width, (uint32_t)&height);
                uint32_t x = Read32(first_button + 0xac) + (uint32_t)((int32_t)width / 2);
                uint32_t y = Read32(first_button + 0xb4) + (uint32_t)((int32_t)height / 2);
                CALL(PointerGlide_Start, Pointer_Object, x, y);
                return;
            } else {
                uint32_t neighbor_button = Read32(Read32(next_slot + 4));
                uint32_t width, height;
                uint32_t surface = CALL(ImageList_Get, neighbor_button + 0x10, 0);
                uint32_t vtbl = Read32(surface);
                CALL_THIS(Read32(vtbl + 0x38), surface, (uint32_t)&width, (uint32_t)&height);
                uint32_t x = Read32(neighbor_button + 0xac) + (uint32_t)((int32_t)width / 2);
                uint32_t y = Read32(neighbor_button + 0xb4) + (uint32_t)((int32_t)height / 2);
                CALL(PointerGlide_Start, Pointer_Object, x, y);
                return;
            }
        }
        slot += 0x10;
    }

    {
        uint32_t first_button = Read32(Read32(slots + 4));
        uint32_t layout = first_button + 0x10;
        uint32_t current_page = 0, width, height;
        uint32_t pager = Read32(first_button + 0x60);
        CALL_THIS(Read32(Read32(pager)), pager, (uint32_t)&current_page);
        uint32_t page = current_page;
        uint32_t layout_vtbl = Read32(layout);
        CALL_THIS(Read32(layout_vtbl + 0x8), layout, page, 0xffffffffu);
        uint32_t page_flags = Read32(layout + 0x28);
        Write32(page_flags + page * 4, 0);
        uint32_t images = Read32(layout + 0x60);
        uint32_t surface = Read32(images + page * 8 + 4);
        uint32_t vtbl = Read32(surface);
        CALL_THIS(Read32(vtbl + 0x38), surface, (uint32_t)&width, (uint32_t)&height);
        uint32_t x = Read32(first_button + 0xac) + (uint32_t)((int32_t)width / 2);
        uint32_t y = Read32(first_button + 0xb4) + (uint32_t)((int32_t)height / 2);
        CALL(PointerGlide_Start, Pointer_Object, x, y);
    }
}
