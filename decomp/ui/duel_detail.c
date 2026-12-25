/* The card detail panel of a duel */
#include "../types/card_info.h"
#include "../pictures.h"

/* constructor for the duel detail object, derived from CardInfo_Construct,
 * loads "Mege/y/duel/detail/detail.txt" and sets layout fields */
GAME_FN(0x41be80, THISCALL, uint8_t *, DuelDetail_Construct, (uint8_t *self)) {
    DuelDetail *detail = (DuelDetail *)self;
    uint8_t alloc_file = ORIG_STACK(uint8_t, 0x12);
    uint8_t alloc_prefix = ORIG_STACK(uint8_t, 0x13);
    uint32_t file_name[4];
    uint32_t prefix_name[4];
    uint32_t full_name[4];
    uint32_t file;
    uint32_t prefix;
    uint32_t *layout_vtbl;
    uint32_t index;
    void *shared;

    CALL(CardInfo_Construct, self);
    CALL(ImageList_ConstructBase, &detail->pictures);
    CALL(Vector_Construct, &detail->pictures.list.images);
    detail->pictures.list.vtbl = ADDR(ImageList_Vtable);
    detail->pictures.list.has_load_options = 0;
    detail->pictures.list.load_option_c = 0;
    detail->pictures.list.load_option_b = 0;
    detail->pictures.list.load_option_a = 0;
    CALL(Vector_ConstructWithAlloc, &detail->pictures.name, &alloc_file);
    detail->pictures.list.vtbl = ADDR(Layout_Vtable);
    CALL(ScrollBar_ConstructBase, &detail->scroll);
    detail->scroll.control.vtbl = ADDR(DetailScrollBar_Vtable);
    detail->info.vtbl = ADDR(DuelDetail_Vtable);
    file = CALL(String_Construct, file_name, STR(0x5eb928, "duel/detail/detail.txt"), &alloc_file);
    prefix = CALL(String_Construct, prefix_name, STR(0x5eb5e0, "Mege/y/"), &alloc_prefix);
    CALL(String_Concat, full_name, prefix, file);
    layout_vtbl = (uint32_t *)detail->pictures.list.vtbl;
    CALL_THIS(layout_vtbl[0], &detail->pictures, full_name[0], full_name[1], full_name[2], full_name[3]);
    CALL(String_Tidy, prefix_name, 1);
    CALL(String_Tidy, file_name, 1);

    shared = detail->pictures.list.ref.obj;
    index = 2;
    CALL_THIS(*(uint32_t *)*(uint32_t **)shared, shared, &index);
    layout_vtbl = (uint32_t *)detail->pictures.list.vtbl;
    CALL_THIS(layout_vtbl[2], &detail->pictures, index, 0xffffffff);
    FIELD(uint32_t *, &detail->pictures, 0x28)[index] = 0;
    CALL(DetailScrollBar_Attach, &detail->scroll, ((OwnedPtr *)detail->pictures.list.images.first)[index].ptr);

    detail->info.left = 8;
    detail->info.scroll = &detail->scroll;
    detail->info.top = 0x16d;
    detail->info.text_color = 0x101010;
    detail->info.stats_color = 0x101010;
    detail->info.right = 0xb8;
    detail->info.name_color = 0xffffff;
    detail->info.type_color = 0x7f;
    detail->info.bottom = 0x20e;
    return self;
}

GAME_DELETE(0x41c430, DuelDetail_Delete, DuelDetail_Destruct)

/* lets go of the reference a control holds to the game: unhook it from the ring, delete the game when this was the last one */
static void Control_ReleaseGame(Control *control) {
    SharedRef *game = &control->game;
    control->vtbl = ADDR(Control_Vtable);
    game->vtbl = ADDR(MouseRef_Vtable);
    if (game->next != NULL) {
        if (game == game->next) {
            void *obj = game->obj;
            if (obj != NULL) {
                VCALL(obj, 0x24, 1);
            }
        } else {
            game->next->prev = game->prev;
            game->prev->next = game->next;
        }
        game->prev = NULL;
        game->next = NULL;
    }
    game->obj = NULL;
    game->vtbl = ADDR(BaseRef_Vtable);
}

/* tears the detail panel down: its scroll bar, the duel pictures, then the card info and its text */
GAME_FN(0x41c4d0, THISCALL, uint32_t, DuelDetail_Destruct, (DuelDetail *self)) {
    Control_ReleaseGame(&self->scroll.control);

    char *name_text = self->pictures.name.text;
    if (name_text != NULL) {
        uint8_t *users = (uint8_t *)name_text - 1;
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    self->pictures.name.text = NULL;
    self->pictures.name.length = 0;
    self->pictures.name.room = 0;
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);

    CALL_THIS(ImageList_Vtable[5], &self->pictures.list, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->pictures.list.images);
    CALL(OwnVec_Clear, &self->pictures.list.images);
    CALL(AssetList_Destruct, &self->pictures.list);

    self->info.vtbl = ADDR(CardInfo_Vtable);
    FIELD(uint32_t, self->info.text_sprite, 0) = (ADDR(TextLayoutRef_BaseVtable) + 0x30);  /* the TextSprite's vtable */
    CALL(Font_Destruct, &self->info.text_sprite[0x80]);
    CALL(Surface_Destruct, self->info.text_sprite);

    CALL(SharedRef_DestructTextLayout, &self->info.text_layout.layout);
    self->info.text_layout.vtbl = ADDR(TextLayoutRef_BaseVtable);

    self->info.style.vtbl = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    CALL(SharedRef_Release, &self->info.style);
    self->info.style.vtbl = ADDR(BaseRef_Vtable);

    CALL(String_Tidy, &self->info.html, 1);
    CALL(String_Tidy, &self->info.pictures.name, 1);
    CALL(ImageList_Destruct, &self->info.pictures.list);
    CALL(CardArt_DestructBase, &self->info.art_user_vtbl);

    return CALL(ScreenObject_Destruct, self);
}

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

/* Clears a manager-assigned slot index and dispatches an event object supplied by the caller */
GAME_FN(0x41c8b0, THISCALL, uint32_t, DuelDetail_DrawFrameRow, (uint8_t *self, uint32_t *dispatcher, uint32_t event)) {
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0x8);
    *slot = 1;

    uint32_t *manager = *(uint32_t **)(self + 0x230);
    VCALL(manager, 0, slot);

    uint32_t index = *slot;
    VCALL(self + 0x1e0, 8, index, 0xffffffffu);

    index = *slot;
    uint32_t *slot_table = *(uint32_t **)(self + 0x208);
    slot_table[index] = 0;

    uint32_t *entry_table = *(uint32_t **)(self + 0x240);
    uint32_t entry = entry_table[index * 2 + 1];
    uint32_t count = *(uint32_t *)(self + 0x1bc);
    return VCALL(dispatcher, 0xc, entry, count - 1, event, 0, 0, 0);
}
