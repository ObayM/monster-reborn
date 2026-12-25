#include "../types/card_view.h"
#include "../types/duel.h"
#include "../types/duel_list.h"
#include "../pictures.h"

typedef struct ConstructFrame {
    uint8_t unknown_00[0x10];
    uint32_t value;             /* 0x10  the place, then each card */
    int32_t width;              /* 0x14 */
    int32_t height;             /* 0x18 */
    uint16_t spot;              /* 0x1c */
    DuelList *self;             /* 0x20 */
    uint32_t view;              /* 0x24 */
    String path;                /* 0x28 */
    String prefix;              /* 0x38 */
    String copy;                /* 0x48 */
    uint8_t unknown_58[0x10];
    uint32_t scratch;           /* 0x68 */
    uint32_t count;             /* 0x6c */
} ConstructFrame;

static uint32_t Text_Length(const uint8_t *text) {
    uint32_t count = 0;
    while (text[count] != 0) count++;
    return count;
}

/* constructs a duel/fusion list window object and its subobjects */
GAME_FN(0x43a060, THISCALL, uint32_t, DuelList_Construct, (DuelList *self, uint32_t player, uint32_t kind)) {
    ConstructFrame *frame = (ConstructFrame *)guest_frame();
    uint32_t *scratch = &frame->scratch;
    uint32_t *count_slot = &frame->count;
    uint32_t joined[4];

    frame->self = self;
    CALL(ScreenObject_Construct, self, 1);

    self->popup.vtbl = ADDR(Popup_Vtable);
    self->popup.answer = 0;
    self->popup.dragging = 0;
    self->popup.done = 0;
    self->popup.layer = 0x700;
    self->popup.fade = 0x100;
    self->kind = kind;
    self->player = player;

    *scratch = (uint32_t)(&self->pictures);
    CALL(ImageList_Construct, &self->pictures);
    self->pictures.name.alloc = (uint8_t)*scratch;
    CALL(String_Tidy, &self->pictures.name, 0);
    self->pictures.list.vtbl = ADDR(Layout_Vtable);

    *scratch = (uint32_t)(&self->mark_pictures);
    CALL(ImageList_Construct, &self->mark_pictures);
    self->mark_pictures.name.alloc = (uint8_t)*scratch;
    CALL(String_Tidy, &self->mark_pictures.name, 0);
    self->mark_pictures.list.vtbl = ADDR(Layout_Vtable);

    CALL(Array_ConstructEach, self->slots, 0x10, 5, AT_SharedRef_InitEmptyCardView, AT_SharedRef_DestructCardView);
    self->cards.alloc = (uint8_t)*scratch;
    self->cards.first = NULL;
    self->cards.last = NULL;
    self->cards.end = NULL;

    *scratch = (uint32_t)(&self->scroll);
    CALL(ScrollBar_ConstructBase, &self->scroll);
    CALL(Layout_Construct, &self->scroll.pictures);
    self->scroll.control.vtbl = ADDR(DuelScrollBar_Vtable);
    self->popup.vtbl = ADDR(DuelList_Vtable);

    uint32_t icon_text = CALL(String_Construct, &frame->prefix, STR(0x5eba00, "duel/list_icon/list_icon.txt"), scratch);
    uint32_t base_text = CALL(String_Construct, &frame->path, STR(0x5eb5e0, "Mege/y/"), count_slot);

    CALL(String_Concat, joined, base_text, icon_text);
    VCALL(&self->mark_pictures, 0, joined[0], joined[1], joined[2], joined[3]);

    CALL(String_Tidy, &frame->path, 1);
    CALL(String_Tidy, &frame->prefix, 1);

    uint8_t path_alloc = (uint8_t)*scratch;
    self->selected_slot = 0;
    self->frames = 0;
    self->unknown_1bc = 0;
    frame->path.alloc = path_alloc;
    CALL(String_Tidy, &frame->path, 0);

    uint32_t folder_len = Text_Length((const uint8_t *)STR(0x5eb9f4, "duel/list/"));
    CALL(String_AssignN, &frame->path, STR(0x5eb9f4, "duel/list/"), folder_len);

    uint32_t list_kind = self->kind;
    uint32_t place_code;
    uint32_t file_name;
    if (list_kind == LIST_FUSION) {
        place_code = PLACE_FUSION;
        file_name = STR(0x5eb9dc, "fusionlist");
    } else if (list_kind == LIST_SELECT) {
        place_code = PLACE_DECK;
        file_name = STR(0x5eb9c4, "selectlist");
    } else if (list_kind == LIST_GRAVE) {
        place_code = PLACE_GRAVE;
        file_name = STR(0x5eb9e8, "gravelist");
    } else if (list_kind == LIST_BANISHED) {
        place_code = PLACE_BANISHED;
        file_name = STR(0x5eb9d0, "excludelist");
    } else {
        place_code = 0xffffffff;
        file_name = STR(0x5eb9c4, "selectlist");
    }
    frame->value = place_code;
    uint32_t file_len = Text_Length((const uint8_t *)file_name);
    CALL(String_AppendN, &frame->path, (uint8_t *)file_name, file_len);

    uint32_t other_seat = (uint32_t)((uint8_t)(~Duel_Seats)) & 1u;
    *(uint8_t *)scratch = (self->player == other_seat) ? '2' : '1';
    CALL(String_AppendFill, &frame->path, 1, *scratch);

    uint32_t tail_len = Text_Length((const uint8_t *)ADDR(Text_TxtSuffix));
    CALL(String_AppendN, &frame->path, (uint8_t *)ADDR(Text_TxtSuffix), tail_len);

    uint32_t path_text = (uint32_t)frame->path.text;
    if (path_text == 0) path_text = ADDR(String_Empty);
    uint32_t copy_text = CALL(String_Construct, &frame->copy, path_text, scratch);
    uint32_t base_text2 = CALL(String_Construct, &frame->prefix, STR(0x5eb5e0, "Mege/y/"), count_slot);

    CALL(String_Concat, joined, base_text2, copy_text);
    VCALL(&self->pictures, 0, joined[0], joined[1], joined[2], joined[3]);

    CALL(String_Tidy, &frame->prefix, 1);
    CALL(String_Tidy, &frame->copy, 1);
    CALL(String_Tidy, &frame->path, 1);

    CALL(DuelList_CollectByKind, self);
    uint32_t count = CALL(DuelList_GetCount, self);

    uint8_t old_shown = self->scroll.shown;
    *count_slot = count;
    uint8_t new_shown = ((int32_t)count > 5) ? 1 : 0;
    if (old_shown != new_shown) {
        self->scroll.shown = new_shown;
        self->scroll.unknown_34 = 0xffffffff;
    }

    self->popup.x = GAME_VAR(uint32_t, 0x5db570);
    self->popup.y = 0x12c;

    *(uint8_t *)scratch = self->scroll.shown;
    uint32_t picture = CALL(ImageList_Get, &self->pictures, *scratch & 0xffu);
    VCALL(picture, SURFACE_GET_SIZE, &frame->width, &frame->height);

    uint32_t width = frame->width;
    uint32_t height = frame->height;
    self->popup.width = width;
    uint32_t layout_kind = self->kind;
    self->popup.height = height;

    uint32_t entries = self->pictures.list.names;
    CALL(ScrollBar_LoadLayout, &self->scroll, *(uint32_t *)(entries + 0x10), layout_kind);

    entries = self->pictures.list.names;
    VCALL(&self->scroll, CONTROL_SET_POSITION, 0, *(uint32_t *)(entries + 0x14) - self->popup.height / 2);

    uint32_t shown_count = *count_slot;
    self->scroll.value = 0;
    if ((int32_t)shown_count > 5) {
        self->scroll.minimum = 0;
        self->scroll.maximum = shown_count - 5;
        self->scroll.unknown_34 = 0xffffffff;
    }

    uint8_t face_up = 1;
    if (self->kind == 0x29) {
        face_up = 0;
        self->player ^= 1;
    }
    uint32_t spot = ((uint32_t)(face_up & 1) << 14) | (frame->value & 0x1f);
    frame->spot = (uint16_t)((spot << 1) | (self->player & 1));
    for (*scratch = 0; (int32_t)*scratch < (int32_t)*count_slot;) {
        uint32_t card = CALL(DuelList_GetCard, self, *scratch);
        frame->value = card;

        uint32_t memory = CALL(Mem_Alloc, 0xb8);
        frame->view = memory;

        CardView *view = memory == 0 ? NULL : (CardView *)CALL(CardView_Construct, memory, card);

        VCALL(CardArt_MiniList, 8, frame->value, 0xffffffff);

        uint32_t layer = *scratch + 0x701;
        view->upright = 1;
        view->layer = layer;
        CALL(CardView_MoveTo, view, &frame->spot);
        CALL(CardView_SnapToSpot, view);

        SharedRef *slot = &self->slots[*scratch];
        VCALL(slot, 4);

        if (view) {
            slot->obj = view;
            slot->prev = slot;
            slot->next = slot;
        }

        uint32_t next_index = *scratch + 1;
        view->active = 0;
        view->visible = 0;
        *scratch = next_index;
        if (!((int32_t)next_index < 5)) break;
    }

    return (uint32_t)self;
}
