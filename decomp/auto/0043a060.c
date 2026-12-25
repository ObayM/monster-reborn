#include "../types/duel_list.h"
#include "../pictures.h"

static uint32_t StrLen_43a060(const uint8_t *text) {
    uint32_t count = 0;
    while (text[count] != 0) count++;
    return count;
}

/* constructs a duel/fusion list window object and its subobjects */
GAME_FN(0x43a060, THISCALL, uint32_t, DuelList_Construct, (uint32_t self, uint32_t player, uint32_t kind)) {
    uint8_t *list = (uint8_t *)self;
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *alloc_a = (uint32_t *)(frame + 0x68);
    uint32_t *alloc_b = (uint32_t *)(frame + 0x6c);
    uint32_t *value_slot = (uint32_t *)(frame + 0x10);
    uint32_t *width_slot = (uint32_t *)(frame + 0x14);
    uint32_t *height_slot = (uint32_t *)(frame + 0x18);
    uint16_t *spot_slot = (uint16_t *)(frame + 0x1c);
    uint32_t *view_slot = (uint32_t *)(frame + 0x24);
    uint8_t *path = frame + 0x28;
    uint8_t *prefix = frame + 0x38;
    uint8_t *copy = frame + 0x48;
    uint32_t joined[4];

    *(uint32_t *)(frame + 0x20) = self;
    CALL(ScreenObject_Construct, list, 1);

    *(uint32_t *)list = ADDR(Popup_Vtable);
    *(uint32_t *)(list + 0x10) = 0;
    *(uint8_t *)(list + 0x18) = 0;
    *(uint8_t *)(list + 0x19) = 0;
    *(uint32_t *)(list + 0x0c) = 0x700;
    *(uint32_t *)(list + 0x14) = 0x100;
    *(uint32_t *)(list + 0x38) = kind;
    *(uint32_t *)(list + 0x34) = player;

    *alloc_a = (uint32_t)(list + 0x40);
    CALL(ImageList_Construct, list + 0x40);
    uint8_t mark_alloc = (uint8_t)*alloc_a;
    *(uint8_t *)(list + 0xbc) = mark_alloc;
    CALL(String_Tidy, list + 0xbc, 0);
    *(uint32_t *)(list + 0x40) = ADDR(Layout_Vtable);

    *alloc_a = (uint32_t)(list + 0xcc);
    CALL(ImageList_Construct, list + 0xcc);
    uint8_t mark_name_alloc = (uint8_t)*alloc_a;
    *(uint8_t *)(list + 0x148) = mark_name_alloc;
    CALL(String_Tidy, list + 0x148, 0);
    *(uint32_t *)(list + 0xcc) = ADDR(Layout_Vtable);

    CALL(Array_ConstructEach, list + 0x158, 0x10, 5, AT_SharedRef_InitEmptyCardView, AT_SharedRef_DestructCardView);
    uint8_t cards_alloc = (uint8_t)*alloc_a;
    *(uint32_t *)(list + 0x1ac) = 0;
    *(uint8_t *)(list + 0x1a8) = cards_alloc;
    *(uint32_t *)(list + 0x1b0) = 0;
    *(uint32_t *)(list + 0x1b4) = 0;

    *alloc_a = (uint32_t)(list + 0x1c0);
    CALL(ScrollBar_ConstructBase, list + 0x1c0);
    CALL(Layout_Construct, list + 0x224);
    *(uint32_t *)(list + 0x1c0) = ADDR(DuelScrollBar_Vtable);
    *(uint32_t *)list = ADDR(DuelList_Vtable);

    uint32_t icon_text = CALL(String_Construct, prefix, STR(0x5eba00, "duel/list_icon/list_icon.txt"), alloc_a);
    uint32_t base_text = CALL(String_Construct, path, STR(0x5eb5e0, "Mege/y/"), alloc_b);

    CALL(String_Concat, joined, base_text, icon_text);
    uint32_t mark_vtbl = *(uint32_t *)(list + 0xcc);
    CALL_THIS(((uint32_t *)mark_vtbl)[0], list + 0xcc, joined[0], joined[1], joined[2], joined[3]);

    CALL(String_Tidy, path, 1);
    CALL(String_Tidy, prefix, 1);

    uint8_t path_alloc = (uint8_t)*alloc_a;
    *(uint32_t *)(list + 0x1b8) = 0;
    *(uint32_t *)(list + 0x3c) = 0;
    *(uint32_t *)(list + 0x1bc) = 0;
    *path = path_alloc;
    CALL(String_Tidy, path, 0);

    uint32_t folder_len = StrLen_43a060((const uint8_t *)STR(0x5eb9f4, "duel/list/"));
    CALL(String_AssignN, path, STR(0x5eb9f4, "duel/list/"), folder_len);

    uint32_t list_kind = *(uint32_t *)(list + 0x38);
    uint32_t place_code;
    uint32_t file_name;
    if (list_kind == LIST_FUSION) {
        place_code = 0xc;
        file_name = STR(0x5eb9dc, "fusionlist");
    } else if (list_kind == LIST_SELECT) {
        place_code = 0xd;
        file_name = STR(0x5eb9c4, "selectlist");
    } else if (list_kind == LIST_GRAVE) {
        place_code = 0xe;
        file_name = STR(0x5eb9e8, "gravelist");
    } else if (list_kind == LIST_BANISHED) {
        place_code = 0xf;
        file_name = STR(0x5eb9d0, "excludelist");
    } else {
        place_code = 0xffffffff;
        file_name = STR(0x5eb9c4, "selectlist");
    }
    *value_slot = place_code;
    uint32_t file_len = StrLen_43a060((const uint8_t *)file_name);
    CALL(String_AppendN, path, (uint8_t *)file_name, file_len);

    uint8_t seats = Duel_Seats;
    uint32_t other_seat = (uint32_t)((uint8_t)(~seats)) & 1u;
    uint8_t seat_digit = (*(uint32_t *)(list + 0x34) == other_seat) ? (uint8_t)0x32 : (uint8_t)0x31;
    *(uint8_t *)alloc_a = seat_digit;
    CALL(String_AppendFill, path, 1, *alloc_a);

    uint32_t tail_len = StrLen_43a060((const uint8_t *)ADDR(Text_TxtSuffix));
    CALL(String_AppendN, path, (uint8_t *)ADDR(Text_TxtSuffix), tail_len);

    uint32_t path_text = *(uint32_t *)(path + 4);
    if (path_text == 0) path_text = ADDR(String_Empty);
    uint32_t copy_text = CALL(String_Construct, copy, path_text, alloc_a);
    uint32_t base_text2 = CALL(String_Construct, prefix, STR(0x5eb5e0, "Mege/y/"), alloc_b);

    CALL(String_Concat, joined, base_text2, copy_text);
    uint32_t card_vtbl = *(uint32_t *)(list + 0x40);
    CALL_THIS(((uint32_t *)card_vtbl)[0], list + 0x40, joined[0], joined[1], joined[2], joined[3]);

    CALL(String_Tidy, prefix, 1);
    CALL(String_Tidy, copy, 1);
    CALL(String_Tidy, path, 1);

    CALL(DuelList_CollectByKind, list);
    uint32_t count = CALL(DuelList_GetCount, list);

    uint8_t old_shown = *(uint8_t *)(list + 0x1fc);
    *alloc_b = count;
    uint8_t new_shown = ((int32_t)count > 5) ? 1 : 0;
    if (old_shown != new_shown) {
        *(uint8_t *)(list + 0x1fc) = new_shown;
        *(uint32_t *)(list + 0x1f4) = 0xffffffff;
    }

    *(uint32_t *)(list + 0x1c) = GAME_VAR(uint32_t, 0x5db570);
    *(uint32_t *)(list + 0x20) = 0x12c;

    uint8_t shown = *(uint8_t *)(list + 0x1fc);
    *(uint8_t *)alloc_a = shown;
    uint32_t shown_index = *alloc_a & 0xffu;
    uint32_t picture = CALL(ImageList_Get, list + 0x40, shown_index);
    uint32_t picture_vtbl = *(uint32_t *)picture;
    CALL_THIS(((uint32_t *)picture_vtbl)[14], picture, width_slot, height_slot);

    uint32_t width = *width_slot;
    uint32_t height = *height_slot;
    *(uint32_t *)(list + 0x2c) = width;
    uint32_t layout_kind = *(uint32_t *)(list + 0x38);
    *(uint32_t *)(list + 0x30) = height;

    uint32_t entries = *(uint32_t *)(list + 0x48);
    uint32_t entry_x = *(uint32_t *)(entries + 0x10);
    CALL(ScrollBar_LoadLayout, list + 0x1c0, entry_x, layout_kind);

    entries = *(uint32_t *)(list + 0x48);
    uint32_t scroll_vtbl = *(uint32_t *)(list + 0x1c0);
    uint32_t entry_y = *(uint32_t *)(entries + 0x14);
    uint32_t window_height = *(uint32_t *)(list + 0x30);
    int32_t half_height = ((int32_t)window_height) / 2;
    entry_y -= (uint32_t)half_height;
    CALL_THIS(((uint32_t *)scroll_vtbl)[3], list + 0x1c0, 0, entry_y);

    uint32_t shown_count = *alloc_b;
    *(uint32_t *)(list + 0x214) = 0;
    if ((int32_t)shown_count > 5) {
        uint32_t extra = shown_count + 0xfffffffb;
        *(uint32_t *)(list + 0x218) = 0;
        *(uint32_t *)(list + 0x21c) = extra;
        *(uint32_t *)(list + 0x1f4) = 0xffffffff;
    }

    uint32_t spot_kind = *(uint32_t *)(list + 0x38);
    uint8_t face_up = 1;
    if (spot_kind == 0x29) {
        uint32_t seat = *(uint32_t *)(list + 0x34);
        face_up = 0;
        seat ^= 1;
        *(uint32_t *)(list + 0x34) = seat;
    }
    uint32_t seat_now = *(uint32_t *)(list + 0x34);
    face_up &= 1;
    uint32_t spot = ((uint32_t)face_up << 14) | ((*value_slot) & 0x1f);
    spot = (spot << 1) | (seat_now & 1);
    *spot_slot = (uint16_t)spot;
    *alloc_a = 0;

    while (1) {
        if ((int32_t)(*alloc_a) >= (int32_t)(*alloc_b)) break;

        uint32_t index = *alloc_a;
        uint32_t card = CALL(DuelList_GetCard, list, index);
        *value_slot = card;

        uint32_t raw_view = CALL(Mem_Alloc, 0xb8);
        *view_slot = raw_view;

        uint32_t view;
        if (raw_view == 0) {
            view = 0;
        } else {
            view = CALL(CardView_Construct, raw_view, card);
        }

        uint32_t mini_list = (uint32_t)CardArt_MiniList;
        uint32_t mini_vtbl = *(uint32_t *)mini_list;
        CALL_THIS(((uint32_t *)mini_vtbl)[2], mini_list, *value_slot, 0xffffffff);

        uint32_t layer_id = (*alloc_a) + 0x701;
        *(uint8_t *)(view + 0x21) = 1;
        *(uint32_t *)(view + 0x0c) = layer_id;
        CALL(CardView_MoveTo, view, spot_slot);
        CALL(CardView_SnapToSpot, view);

        uint32_t slot = (uint32_t)(list + 0x158 + (*alloc_a) * 0x10);
        uint32_t slot_vtbl = *(uint32_t *)slot;
        CALL_THIS(((uint32_t *)slot_vtbl)[1], slot);

        if (view != 0) {
            *(uint32_t *)(slot + 4) = view;
            *(uint32_t *)(slot + 0xc) = slot;
            *(uint32_t *)(slot + 8) = slot;
        }

        uint32_t next_index = (*alloc_a) + 1;
        *(uint8_t *)(view + 4) = 0;
        *(uint8_t *)(view + 0x20) = 0;
        *alloc_a = next_index;
        if (!((int32_t)next_index < 5)) break;
    }

    return self;
}
