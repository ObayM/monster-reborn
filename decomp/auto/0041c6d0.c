#include "../types/card_info.h"
#include "../pictures.h"

static uint32_t read32(uint32_t a) { return *(volatile uint32_t *)(uintptr_t)a; }
static void write32(uint32_t a, uint32_t v) { *(volatile uint32_t *)(uintptr_t)a = v; }
static uint8_t read8(uint32_t a) { return *(volatile uint8_t *)(uintptr_t)a; }
static void write8(uint32_t a, uint8_t v) { *(volatile uint8_t *)(uintptr_t)a = v; }

/* the two arrows of the detail panel's scroll bar, offsets as in DetailScrollBar */
static void ScrollUp(uint32_t self)
{
    uint32_t bar = read32(self + offsetof(DuelDetail, info.scroll));
    if (read8(bar + offsetof(DetailScrollBar, shown)) != 0) {
        uint32_t value = read32(bar + offsetof(DetailScrollBar, value)) - read32(bar + offsetof(DetailScrollBar, step));
        uint32_t limit = read32(bar + offsetof(DetailScrollBar, minimum));
        write32(bar + offsetof(DetailScrollBar, value), (int32_t)value > (int32_t)limit ? value : limit);
    }
}

static void ScrollDown(uint32_t self)
{
    uint32_t bar = read32(self + offsetof(DuelDetail, info.scroll));
    if (read8(bar + offsetof(DetailScrollBar, shown)) != 0) {
        uint32_t value = read32(bar + offsetof(DetailScrollBar, value)) + read32(bar + offsetof(DetailScrollBar, step));
        uint32_t limit = read32(bar + offsetof(DetailScrollBar, maximum));
        write32(bar + offsetof(DetailScrollBar, value), (int32_t)value < (int32_t)limit ? value : limit);
    }
}

/* Scrolls the detail panel with the wheel or keys. When another card is asked for (0x10), its picture from the
 * full art list is blitted onto a picture of the panel. */
GAME_FN(0x41c6d0, THISCALL, uint32_t, DuelDetail_Update, (DuelDetail *self)) {
    uint32_t base = (uint32_t)self;
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t index_slot = (uint32_t)(frame + 0x8);
    uint32_t panel_slot = (uint32_t)(frame + 0xc);

    uint32_t scroll_bar = read32(base + offsetof(DuelDetail, info.scroll));
    uint32_t vt = read32(scroll_bar);
    CALL_THIS(read32(vt + 0x34), scroll_bar);

    uint32_t mouse = (uint32_t)Mouse_Object;
    vt = read32(mouse);
    CALL_THIS(read32(vt + 4), mouse, frame + 0x14, frame + 0x10);

    uint32_t layout = base + offsetof(DuelDetail, pictures);
    uint32_t panel = CALL(ImageList_Get, layout, 0);

    vt = read32(panel);
    CALL_THIS(read32(vt + 0x38), panel, frame + 0x1c, frame + 0x18);

    mouse = (uint32_t)Mouse_Object;
    vt = read32(mouse);
    int32_t wheel = (int32_t)CALL_THIS(read32(vt + 0x44), mouse);

    if (wheel > 0) ScrollUp(base);
    else if (wheel < 0) ScrollDown(base);

    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, 0x17)) ScrollUp(base);
    else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, 0x18)) ScrollDown(base);

    uint32_t shown = read32(base + offsetof(DuelDetail, info.shown_card));
    uint32_t asked = read32(base + offsetof(DuelDetail, info.card));
    if (shown == asked) return shown;

    uint32_t loader = read32(base + offsetof(DuelDetail, pictures.list.ref.obj));
    write32(index_slot, 0);
    uint32_t loader_vt = read32(loader);
    CALL_THIS(read32(loader_vt), loader, index_slot);

    uint32_t index = read32(index_slot);
    uint32_t layout_vt = read32(layout);
    CALL_THIS(read32(layout_vt + 8), layout, index, 0xffffffff);

    uint32_t ages = read32(base + 0x208);
    index = read32(index_slot);
    write32(ages + index * 4, 0);
    uint32_t pictures = read32(base + offsetof(DuelDetail, pictures.list.images.first));
    index = read32(index_slot);
    uint32_t picture = read32(pictures + index * 8 + 4);
    write8(picture + 0x7a, 1);

    uint32_t art = (uint32_t)CardArt_FullList;
    uint32_t card = read32(base + offsetof(DuelDetail, info.card));
    uint32_t art_loader = read32(art + 0x50);
    write32(index_slot, card);
    uint32_t art_loader_vt = read32(art_loader);
    CALL_THIS(read32(art_loader_vt), art_loader, index_slot);

    index = read32(index_slot);
    uint32_t art_vt = read32(art);
    CALL_THIS(read32(art_vt + 8), art, index, 0xffffffff);

    uint32_t art_ages = read32(art + 0x28);
    index = read32(index_slot);
    write32(panel_slot, 0);
    write32(art_ages + index * 4, 0);
    uint32_t art_pictures = read32(art + 0x60);
    index = read32(index_slot);
    uint32_t source = read32(art_pictures + index * 8 + 4);

    uint32_t panel_loader = read32(base + offsetof(DuelDetail, pictures.list.ref.obj));
    uint32_t panel_loader_vt = read32(panel_loader);
    CALL_THIS(read32(panel_loader_vt), panel_loader, panel_slot);

    index = read32(panel_slot);
    layout_vt = read32(layout);
    CALL_THIS(read32(layout_vt + 8), layout, index, 0xffffffff);

    ages = read32(base + 0x208);
    index = read32(panel_slot);
    write32(ages + index * 4, 0);
    pictures = read32(base + offsetof(DuelDetail, pictures.list.images.first));
    index = read32(panel_slot);
    uint32_t target = read32(pictures + index * 8 + 4);

    return CALL(Surface_BlitConvert, target, source, 2, 0x4a, 0, 0, 0);
}
