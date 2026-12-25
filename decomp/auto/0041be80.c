#include "../types/card_info.h"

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
