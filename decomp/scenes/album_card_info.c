/* Card details of the card list screen */
#include "../types/asset_list.h"
#include "../types/card_album.h"
#include "../types/font.h"
#include "../pictures.h"

GAME_EMPTY_INIT(0x47cbb0, AlbumCardInfo_StaticInit)

/* constructor for a detail-list UI object: builds sub-objects, loads list/list_detail.txt, and initializes layout fields */
GAME_FN(0x47cbe0, THISCALL, uint32_t, AlbumCardInfo_Construct, (AlbumCardInfo *self)) {
    /* the empty allocator bytes of the two local strings: whatever earlier calls left there */
    uint8_t file_alloc = ORIG_STACK(uint8_t, 0x12);
    uint8_t folder_alloc = ORIG_STACK(uint8_t, 0x13);
    Layout *pictures = &self->pictures;
    AlbumScrollBar *scroll = &self->scroll;

    CALL(CardInfo_Construct, &self->info);
    CALL(ImageList_Construct, pictures);
    pictures->name.alloc = file_alloc;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    CALL(ScrollBar_ConstructBase, scroll);
    CALL(Layout_Construct, &scroll->pictures);
    FIELD(uint32_t, scroll, 0) = ADDR(AlbumScrollBar_Vtable);
    self->info.vtbl = ADDR(AlbumCardInfo_Vtable);

    uint32_t file[4], folder[4], path[4];
    uint8_t *file_text = (uint8_t *)CALL(String_Construct, file, STR(0x5ec6e0, "list/list_detail.txt"), &file_alloc);
    uint8_t *folder_text = (uint8_t *)CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &folder_alloc);
    CALL(String_Concat, path, folder_text, file_text);
    VCALL(pictures, 0, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, folder, 1);
    CALL(String_Tidy, file, 1);
    VCALL(pictures, 8, 0, 0xffffffff);
    CALL(ImageList_Get, CardArt_FullList, 0);

    CALL(AlbumScrollBar_Load, scroll, FIELD(uint32_t, pictures->list.names, 0x20));
    int32_t scroll_pos = FIELD(int32_t, pictures->list.names, 0x24);
    VCALL(scroll, 4, scroll_pos / 1000, scroll_pos % 1000);
    self->info.scroll = (DetailScrollBar *)scroll;

    int32_t text_origin = FIELD(int32_t, pictures->list.names, 0xc);
    int32_t text_extent = FIELD(int32_t, pictures->list.names, 0x14);
    self->info.name_color = 0xeaff;
    self->info.type_color = 0xc5;
    self->info.text_color = 0xffffff;
    self->info.stats_color = 0x5f3e5a;
    self->info.left = text_origin / 1000 + 3;
    self->info.top = text_origin % 1000 + 1;
    self->info.right = text_extent / 1000 - 5;
    self->info.bottom = text_extent % 1000;
    return (uint32_t)self;
}

GAME_DELETE(0x47cde0, AlbumCardInfo_Delete, AlbumCardInfo_Destruct)

/* destructor: releases the layout's name string and pictures, then resets the control base and leaves the mouse's ring */
GAME_FN(0x47ce00, THISCALL, void, AlbumScrollBar_Destruct, (AlbumScrollBar *self)) {
    uint32_t text = (uint32_t)self->pictures.name.text;
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = count - 1;
        }
    }
    self->pictures.name.text = NULL;
    self->pictures.name.length = 0;
    self->pictures.name.room = 0;

    Layout *pictures = &self->pictures;
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);
    Vector *images = &pictures->list.images;
    CALL(OwnVec_Erase, images, (OwnedPtr *)images->first, (OwnedPtr *)images->last);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, pictures);

    Control *control = (Control *)self;
    SharedRef *game = &control->game;
    control->vtbl = ADDR(Control_Vtable);
    game->vtbl = ADDR(MouseRef_Vtable);
    if (game->next) {
        if (game->next == game) {
            if (game->obj) VCALL(game->obj, 0x24, 1);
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

/* Destroys the album card detail panel: its scroll bar, both picture layouts and the card info base. */
GAME_FN(0x47cf20, THISCALL, uint32_t, AlbumCardInfo_Destruct, (AlbumCardInfo *self))
{
    CALL(String_Tidy, &self->scroll.pictures.name, 1);

    FIELD(uint32_t, self, 0x2d0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), (uint8_t *)self + 0x2d0, 0x7fffffff);

    CALL(OwnVec_DeleteAll, &self->scroll.pictures.list.images);
    CALL(OwnVec_Clear, &self->scroll.pictures.list.images);
    CALL(AssetList_Destruct, (AssetList *)&self->scroll.pictures.list);

    Control *bar = (Control *)&self->scroll;
    bar->vtbl = ADDR(Control_Vtable);
    bar->game.vtbl = ADDR(MouseRef_Vtable);
    CALL(SharedRef_Unlink, &bar->game);
    bar->game.vtbl = ADDR(BaseRef_Vtable);

    uint32_t text = FIELD(uint32_t, self, 0x260);
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, (void *)(text - 1));
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }
    String_Reset(&self->pictures.name);

    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures.list, 0x7fffffff);

    CALL(OwnVec_DeleteAll, &self->pictures.list.images);
    CALL(OwnVec_Clear, &self->pictures.list.images);
    CALL(AssetList_Destruct, (AssetList *)&self->pictures.list);

    self->info.vtbl = ADDR(CardInfo_Vtable);

    FIELD(uint32_t, self->info.text_sprite, 0) = (ADDR(TextLayoutRef_BaseVtable) + 0x30);
    CALL(Font_Destruct, (Font *)(self->info.text_sprite + 0x80));
    CALL(Surface_Destruct, (Surface *)self->info.text_sprite);

    CALL(SharedRef_DestructTextLayout, &self->info.text_layout.layout);
    self->info.text_layout.vtbl = ADDR(TextLayoutRef_BaseVtable);

    self->info.style.vtbl = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    CALL(SharedRef_Release, &self->info.style);
    self->info.style.vtbl = ADDR(BaseRef_Vtable);

    CALL(String_Tidy, &self->info.html, 1);
    CALL(String_Tidy, &self->info.pictures.name, 1);
    CALL(ImageList_Destruct, &self->info.pictures.list);
    CALL(CardArt_DestructBase, (uint32_t *)&self->info.art_user_vtbl);

    return CALL(ScreenObject_Destruct, self);
}

GAME_DELETE(0x47d130, AlbumScrollBar_Delete, AlbumScrollBar_Destruct)

/* Updates the album card picture with the selected card's full art. */
GAME_FN(0x47d160, THISCALL, uint32_t, AlbumCardInfo_Scroll, (AlbumCardInfo *self)) {
    CALL(CardInfo_Scroll, self);

    if (self->info.shown_card == self->info.card)
        return self->info.shown_card;

    ImageList *pictures = &self->pictures.list;
    uint32_t *slot_a = (uint32_t *)((uint8_t *)guest_frame() + 0x4);
    uint32_t *slot_b = (uint32_t *)((uint8_t *)guest_frame() + 0x8);

    void *lookup = pictures->ref.obj;
    *slot_a = 0;
    VCALL(lookup, 0, slot_a);

    uint32_t index = *slot_a;
    VCALL(pictures, 8, index, 0xffffffffu);

    int32_t *ages = FIELD(int32_t *, pictures, 0x28);
    index = *slot_a;
    ages[index] = 0;

    Surface *picture = ((OwnedPtr *)pictures->images.first)[*slot_a].ptr;
    picture->keep_pixels = 1;

    ImageList *art_list = &CardArt_FullList->list;
    uint32_t card = self->info.card;
    uint32_t name_entry = pictures->names;
    *slot_a = card;
    void *art_lookup = art_list->ref.obj;
    int32_t position = FIELD(int32_t, name_entry, 4);
    VCALL(art_lookup, 0, slot_a);

    index = *slot_a;
    VCALL(art_list, 8, index, 0xffffffffu);

    ages = FIELD(int32_t *, art_list, 0x28);
    index = *slot_a;
    *slot_b = 0;
    ages[index] = 0;

    Surface *art = ((OwnedPtr *)art_list->images.first)[*slot_a].ptr;

    lookup = pictures->ref.obj;
    VCALL(lookup, 0, slot_b);

    index = *slot_b;
    VCALL(pictures, 8, index, 0xffffffffu);

    ages = FIELD(int32_t *, pictures, 0x28);
    index = *slot_b;
    ages[index] = 0;

    int32_t x = position / 1000;
    int32_t y = position % 1000;
    picture = ((OwnedPtr *)pictures->images.first)[*slot_b].ptr;

    return CALL(Surface_BlitConvert, picture, art, x, y, 0, 0, 0);
}

/* Draws the picture the layout's shared object points at: clears its entry and hands the picture's surface to the handler */
GAME_FN(0x47d280, THISCALL, uint32_t, AlbumCardInfo_DrawCard, (AlbumCardInfo *self, void *handler))
{
    Layout *pictures = &self->pictures;
    uint32_t index = 0;

    void *shared = pictures->list.ref.obj;
    VCALL(shared, 0, &index);
    VCALL(pictures, 8, index, 0xffffffff);

    FIELD(uint32_t *, pictures, 0x28)[index] = 0;
    void *surface = ((OwnedPtr *)pictures->list.images.first)[index].ptr;

    return VCALL(handler, 0xc, surface, 0, 0, 0, 0, 0);
}

/* The same draw, but always the fourth picture of the layout, drawn as one row of the frame */
GAME_FN(0x47d2e0, THISCALL, uint32_t, AlbumCardInfo_DrawFrameRow, (AlbumCardInfo *self, void *handler, uint32_t unused))
{
    Layout *pictures = &self->pictures;
    uint32_t index = 3;
    void *shared = pictures->list.ref.obj;
    uint32_t position = ((uint32_t *)(uintptr_t)pictures->list.names)[3 * 2 + 1];

    VCALL(shared, 0, &index);
    VCALL(pictures, 8, index, 0xffffffff);

    FIELD(uint32_t *, pictures, 0x28)[index] = 0;

    uint32_t height = self->info.bottom - self->info.unknown_1b8 - 1;
    void *surface = ((OwnedPtr *)pictures->list.images.first)[index].ptr;

    return VCALL(handler, 0xc, surface, position, height, 0, 0, 0);
}

/* builds a "Mege/y/" + "list/" + name string, passes it to the handler at this+0x64, then fills in a time breakdown */
typedef struct {
    uint8_t alloc;      /* 0x00 */
    uint8_t pad[3];     /* 0x01 */
    char *ptr;          /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t res;       /* 0x0c */
} Str;
_Static_assert(offsetof(Str, ptr) == 4 && offsetof(Str, len) == 8, "Str");

GAME_FN(0x47d360, THISCALL, void, AlbumScrollBar_Load, (uint8_t *self, const char *name)) {
    Str path = {0};
    uint32_t tail[4] = {0};
    uint32_t head[4] = {0};
    uint32_t file[4] = {0};
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t folder_len, name_len, new_len, i;
    const char *folder;

    path.alloc = (uint8_t)(uintptr_t)name;
    CALL(String_Tidy, &path, 0);

    folder_len = 0;
    folder = (const char *)STR(0x5ec6f8, "list/");
    while (folder[folder_len] != 0) folder_len++;
    if ((uint8_t)CALL(String_Reserve, &path, folder_len, 1)) {
        for (i = 0; i < folder_len; i++) path.ptr[i] = folder[i];
        path.len = folder_len;
        path.ptr[folder_len] = 0;
    }

    name_len = 0;
    while (name[name_len] != 0) name_len++;
    if (!(String_NoPosition - path.len > name_len)) {
        CALL(String_ThrowLengthError);
    }
    if (name_len != 0) {
        new_len = path.len + name_len;
        if ((uint8_t)CALL(String_Reserve, &path, new_len, 0)) {
            char *dst = path.ptr + path.len;
            for (i = 0; i < name_len; i++) dst[i] = name[i];
            CALL(String_SetLength, &path, new_len);
        }
    }

    {
        const char *text = path.ptr ? path.ptr : (const char *)ADDR(String_Empty);
        uint32_t tail_str = CALL(String_Construct, tail, text, frame + 0x58);
        uint32_t head_str = CALL(String_Construct, head, (const char *)STR(0x5eb5e0, "Mege/y/"), frame + 0x13);
        CALL(String_Concat, file, head_str, tail_str);
    }
    {
        uint32_t *vt = *(uint32_t **)(self + 0x64);
        CALL_THIS(vt[0], self + 0x64, file[0], file[1], file[2], file[3]);
    }
    CALL(String_Tidy, head, 1);
    CALL(String_Tidy, tail, 1);

    {
        uint8_t *entries = FIELD(uint8_t *, self, 0x6c);
        int32_t stamp = FIELD(int32_t, entries, 4);
        FIELD(int32_t, self, 0x60) = 0x13;
        FIELD(int32_t, self, 0x40) = stamp / 10000000;
        FIELD(uint8_t, self, 0x50) = 0;
        FIELD(int32_t, self, 0x44) = (stamp / 100000) % 100;
        FIELD(int32_t, self, 0x48) = (stamp / 1000) % 100;
        FIELD(int32_t, self, 0x4c) = stamp % 1000;
    }

    if (path.ptr != NULL) {
        char users = path.ptr[-1];
        if (users == 0 || users == (char)0xff) {
            CALL(Mem_Free, path.ptr - 1);
        } else {
            path.ptr[-1] = (char)(users - 1);
        }
    }
}

/* The scroll bar's value, but only once it is shown (0x3c and 0x54 are the ScrollBar fields before its Layout) */
GAME_FN(0x47d570, THISCALL, uint32_t, AlbumScrollBar_GetValue, (AlbumScrollBar *self))
{
    if (FIELD(uint8_t, self, 0x3c) == 0) {
        return 0;
    }
    return FIELD(uint32_t, self, 0x54);
}

/* asks the mouse where it is, through a temporary shared ref, and tests that spot against the picture of the
 * scroll bar part it is over */
GAME_FN(0x47d580, THISCALL, uint32_t, AlbumScrollBar_HandleMouse, (AlbumScrollBar *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    SharedRef *returned = (SharedRef *)VCALL(self, 0x24, frame + 0x18);
    void *mouse = returned->obj;
    VCALL(mouse, 0x04, frame + 0x0c, frame + 0x08);
    SharedRef *mouse_ref = (SharedRef *)(frame + 0x18);
    mouse_ref->vtbl = ADDR(MouseRef_Vtable);

    SharedRef *next = mouse_ref->next;
    if (next) {
        if (frame + 0x18 == (uint8_t *)next) {
            if (mouse_ref->obj) VCALL(mouse_ref->obj, 0x24, 1);
        } else {
            next->prev = mouse_ref->prev;
            mouse_ref->prev->next = mouse_ref->next;
        }
    }

    /* frame 0x0c and 0x08 hold the mouse x and y, made relative to the scroll bar here */
    int32_t x = FIELD(int32_t, frame, 0x0c) - (FIELD(int32_t, self, 0x14) + FIELD(int32_t, self, 0x18));
    int32_t top = FIELD(int32_t, self, 0x1c);
    int32_t y = FIELD(int32_t, frame, 0x08);
    FIELD(int32_t, frame, 0x0c) = x;
    top += FIELD(int32_t, self, 0x20);
    int32_t arrow = FIELD(int32_t, self, 0x44);
    y -= top;
    FIELD(int32_t, self, 0x24) = 0;
    FIELD(int32_t, frame, 0x08) = y;

    /* which part it is on: top arrow, knob track or bottom arrow */
    int32_t part;
    int32_t *index;
    int32_t first;
    if (y < arrow) {
        part = 0;
        index = (int32_t *)(frame + 0x10);
        first = 4;
    } else if (y >= arrow + FIELD(int32_t, self, 0x4c)) {
        part = 2;
        index = (int32_t *)(frame + 0x14);
        first = 7;
    } else {
        part = 1;
        index = (int32_t *)(frame + 0x10);
        first = 0;
    }

    void *loader = self->pictures.list.ref.obj;
    *index = first;
    VCALL(loader, 0, index);
    VCALL(&self->pictures, 0x08, *index, 0xffffffff);
    FIELD(uint32_t *, &self->pictures, 0x28)[*index] = 0;
    void *picture = ((OwnedPtr *)self->pictures.list.images.first)[*index].ptr;

    int32_t picture_y;
    if (part == 0) {
        picture_y = FIELD(int32_t, frame, 0x08);
    } else if (part == 1) {
        picture_y = FIELD(int32_t, frame, 0x08) - FIELD(int32_t, self, 0x44);
    } else {
        picture_y = FIELD(int32_t, frame, 0x08) - FIELD(int32_t, self, 0x44);
        picture_y -= FIELD(int32_t, self, 0x4c);
    }

    if (VCALL(picture, SURFACE_GET_PIXEL_OPACITY, FIELD(int32_t, frame, 0x0c), picture_y)) return CALL(ScrollBar_SetHitRegion, self);
    return 0;
}

/* draws a scroll bar: its two ends, lit when they're pointed at (pointed_part or reported_part),
 * and the handle, where value is one of maximum places */
GAME_FN(0x47d760, THISCALL, uint32_t, AlbumScrollBar_Draw, (AlbumScrollBar *self, uint32_t dst))
{
    /* the ScrollBar the AlbumScrollBar starts with, same layout as the one in the detail panel */
    DetailScrollBar *bar = (DetailScrollBar *)self->scroll_bar;
    if (!bar->shown)
        return 0;
#define OFFSET(i) ((int *)list->names)[(i) * 2 + 1]   /* 1000 times how far left, plus how far up */
    ImageList *list = &self->pictures.list;
    int x = bar->control.x + bar->control.origin_x;
    int y = bar->control.y + bar->control.origin_y;

    uint32_t pic = CALL(ImageList_Get, list, 0);
    DRAW_PICTURE(dst, pic, x, bar->arrow_length + y, 0);

    int i = (bar->pointed_part == -1) + (bar->reported_part == -1) + 4;
    int offset = OFFSET(i);
    pic = picture(list, &i);
    DRAW_PICTURE(dst, pic, x - offset / 1000, y - offset % 1000, 0);

    i = (bar->pointed_part == 1) + (bar->reported_part == 1) + 7;
    offset = OFFSET(i);
    pic = picture(list, &i);
    DRAW_PICTURE(dst, pic, x - offset / 1000, bar->arrow_length - offset % 1000 + bar->track_length + y, 0);

    int maximum = bar->maximum, value = bar->value, minimum = bar->minimum;
    i = (bar->pointed_part == 3) + (bar->reported_part == 3) + 1;
    int along = 8 - (maximum / 2 + value * 8) / maximum;
    int down;
    if (bar->drag_mode == 3)
        down = bar->drag_position;
    else
        down = ((maximum - minimum) / 2 + (bar->track_length - bar->knob_length) * (value - minimum)) / (maximum - minimum);
    offset = OFFSET(i);
    pic = picture(list, &i);
    DRAW_PICTURE(dst, pic, along - offset / 1000 + x, bar->arrow_length - offset % 1000 + down + y, 0);
    return 0;
}
