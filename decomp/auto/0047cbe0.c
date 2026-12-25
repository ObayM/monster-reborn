#include "../types/card_album.h"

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
