/* Popup list of up to five cards */
#include "../types/card_view.h"
#include "../types/duel.h"
#include "../types/duel_list.h"
#include "../types/keys.h"
#include "../types/number_font.h"
#include "../pictures.h"

GAME_EMPTY_INIT(0x43a030, DuelList_StaticInit)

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

GAME_DELETE(0x43a600, DuelList_Delete, DuelList_Destruct)

GAME_FN(0x43a620, THISCALL, uint32_t, DuelList_Destruct, (DuelList *self)) {
    self->popup.vtbl = ADDR(DuelList_Vtable);

    CALL(String_Tidy, &self->scroll.pictures.name, 1u);
    CALL(ImageList_Destruct, &self->scroll.pictures.list);

    self->scroll.control.vtbl = ADDR(Control_Vtable);
    self->scroll.control.game.vtbl = ADDR(MouseRef_Vtable);
    CALL(SharedRef_Unlink, &self->scroll.control.game);
    self->scroll.control.game.vtbl = ADDR(BaseRef_Vtable);

    CALL(Mem_Free, self->cards.first);
    self->cards.first = NULL;
    self->cards.last = NULL;
    self->cards.end = NULL;

    CALL(Array_DestructEach, (uint32_t)self->slots, 0x10u, 5u, AT_SharedRef_DestructCardView);

    CALL(String_Tidy, &self->mark_pictures.name, 1u);
    self->mark_pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->mark_pictures.list, 0x7fffffffu);
    CALL(OwnVec_DeleteAll, &self->mark_pictures.list.images);
    CALL(OwnVec_Clear, &self->mark_pictures.list.images);
    CALL(AssetList_Destruct, &self->mark_pictures.list);

    CALL(String_Tidy, &self->pictures.name, 1u);
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures.list, 0x7fffffffu);
    CALL(OwnVec_DeleteAll, &self->pictures.list.images);
    CALL(OwnVec_Clear, &self->pictures.list.images);
    CALL(AssetList_Destruct, &self->pictures.list);

    self->popup.vtbl = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}

/* Stores the picked card as the answer. */
GAME_FN(0x43a8f0, THISCALL, uint32_t, DuelList_Choose, (DuelList *self, int32_t slot)) {
    int32_t kind = self->kind;
    if (kind < LIST_DECLARE_FIRST) {
        self->popup.done = 1;
        self->popup.answer = slot;
        return (uint32_t)slot;
    }
    if (kind <= LIST_DECLARE_LAST) {
        uint32_t card = ((uint32_t *)self->cards.first)[slot];
        self->popup.done = 1;
        self->popup.answer = card;
        return card;
    }
    self->popup.done = 1;
    self->popup.answer = slot;
    return (uint32_t)kind;
}

/* which card frames each list to declare from collects */
static int Frame_InDeclareList(uint32_t frame, int32_t list_kind) {
    switch (frame) {
        case 0: return list_kind == 0x2a;
        case 1: return list_kind == 0x2b;
        case 2: return list_kind == 0x2c;
        case 3: return list_kind == 0x2c;
        case 7: return list_kind == 0x2d;
        case 8: return list_kind == 0x2e;
        default: return 0;
    }
}

/* For declaring a card: every card in the packs with the wanted frame. */
GAME_FN(0x43a930, THISCALL, void, DuelList_CollectByKind, (DuelList *self)) {
    int32_t kind = self->kind;
    if (kind < LIST_DECLARE_FIRST || kind > LIST_DECLARE_LAST) return;

    uint32_t mask = CALL(CardPack_GetMaskUpTo);
    uint32_t count = 0;
    for (int32_t card = 1; card < 0x45b; card++) {
        uint32_t entry = CALL(CardPack_GetEntry, card);
        if (((entry & mask) & 0xffff) == 0) continue;
        uint32_t frame = CALL(Card_Frame, card) & 0xffff;
        if (Frame_InDeclareList(frame, kind)) count++;
    }

    uint8_t *begin = self->cards.first;
    uint8_t *end = self->cards.last;
    uint32_t size;
    if (begin == 0) size = 0;
    else size = (uint32_t)(((int32_t)(end - begin)) >> 2);

    if (size < count) {
        uint32_t missing = count - size;
        uint32_t fill[2];
        fill[0] = 0;
        fill[1] = mask;
        end = self->cards.last;
        CALL(Vector_InsertN32, &self->cards, end, missing, fill);
    } else {
        if (begin != 0) {
            uint32_t extra = (uint32_t)(((int32_t)(end - begin)) >> 2);
            if (count < extra) {
                uint8_t *keep = begin + count * 4;
                uint8_t *tail = self->cards.last;
                CALL(Vector_EraseTail32, &self->cards, keep, tail);
            }
        }
    }

    uint32_t inserted = 0;
    uint32_t offset = 0;
    for (int32_t card = 1; card < 0x45b; card++) {
        uint32_t entry = CALL(CardPack_GetEntry, card);
        if (((entry & mask) & 0xffff) == 0) continue;
        uint32_t frame = CALL(Card_Frame, card) & 0xffff;
        if (Frame_InDeclareList(frame, kind)) {
            uint8_t *first = self->cards.first;
            *(uint32_t *)(first + offset) = (uint32_t)card;
            inserted++;
            offset += 4;
        }
    }

    uint8_t *base = self->cards.first;
    CALL(Qsort_Sort, base, inserted, 4, AT_Card_CompareOrder);
}

GAME_FN(0x43ab10, THISCALL, int32_t, DuelList_GetCount, (DuelList *self)) {
    int32_t kind = self->kind;
    if (kind >= LIST_DECLARE_FIRST && kind <= LIST_DECLARE_LAST) {
        if (!self->cards.first) return 0;
        return (int32_t)(self->cards.last - self->cards.first) >> 2;
    }
    return (int32_t)CALL_THIS(AT_Selection_GetCount, self);
}

/* a card of a list to declare, otherwise one of the picked cards */
GAME_FN(0x43ab40, THISCALL, uint32_t, DuelList_GetCard, (DuelList *self, uint32_t index)) {
    int32_t kind = self->kind;
    if (kind >= LIST_DECLARE_FIRST && kind <= LIST_DECLARE_LAST) {
        return ((uint32_t *)self->cards.first)[index];
    }
    return CALL(Selection_GetCardValidated, index);
}

/* the lists to declare show no marks */
GAME_FN(0x43ab70, THISCALL, uint32_t, DuelList_GetMark, (DuelList *self, uint32_t index)) {
    int32_t kind = self->kind;
    if (kind >= LIST_DECLARE_FIRST && kind <= LIST_DECLARE_LAST) return 0;
    return CALL(Selection_BuildEntryFlags, index);
}

/* where one of the five card slots sits on the window */
GAME_FN(0x43aba0, THISCALL, int32_t *, DuelList_GetSlotPos, (DuelList *self, int32_t *out, int32_t index)) {
    uint32_t names = self->pictures.list.names;
    uint8_t shown = self->scroll.shown;
    int32_t height = self->popup.height;
    int32_t slot_y = (int32_t)FIELD(uint32_t, (uint8_t *)names, 4 + shown * 8);

    int32_t sign = (height < 0) ? -1 : 0;
    uint32_t adjusted = (uint32_t)(height - sign);
    int32_t half = (int32_t)((adjusted >> 1) | (adjusted & 0x80000000u));

    int32_t y = slot_y - half + self->popup.y;
    int32_t x = (int32_t)((((uint32_t)index - 2u) << 6) + self->popup.x);

    out[0] = x;
    out[1] = y;
    return out;
}

/* moves the real mouse pointer over the card slot the list has open */
GAME_FN(0x43abf0, THISCALL, uint32_t, DuelList_PointAtSlot, (uint32_t self, uint32_t slot)) {
    /* DuelList_GetSlotPos writes its x,y pair into the caller's own frame and hands the pointer back */
    uint32_t pointer = Pointer_Object;
    uint32_t pos = (uint32_t)((uint8_t *)guest_frame() + 4);
    uint32_t pair = CALL(DuelList_GetSlotPos, self, pos, slot);
    uint32_t arg2 = ((uint32_t *)pair)[1];
    uint32_t arg1 = ((uint32_t *)pair)[0];
    return CALL(PointerGlide_Start, pointer, arg1, arg2);
}

/* marks the five card slots active and moves the pointer to the selected one */
GAME_FN(0x43ac20, THISCALL, uint32_t, DuelList_ShowSlots, (DuelList *self)) {
    for (int i = 0; i < 5; i++) {
        Popup *slot = (Popup *)self->slots[i].obj;
        if (slot != NULL)
            slot->active = 1;
    }
    return CALL(DuelList_PointAtSlot, self, self->selected_slot);
}

GAME_FN(0x43ac50, THISCALL, void, DuelList_HideSlots, (DuelList *self)) {
    for (int i = 0; i < 5; i++) {
        Popup *slot = (Popup *)self->slots[i].obj;
        if (slot != NULL)
            slot->active = 0;
    }
}

/* hit-tests the mouse against the card shown in the slot the scroll bar points at */
GAME_FN(0x43ac70, THISCALL, uint32_t, DuelList_HitTest, (DuelList *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *mouse_x = (uint32_t *)(frame + 0x18);   /* local E-4, [esp+0x18] */
    uint32_t *mouse_y = (uint32_t *)(frame + 0x14);   /* local E-8, [esp+0x14] */
    uint32_t *slot = (uint32_t *)(frame + 0x10);      /* local E-0xc, [esp+0x10] */

    VCALL(Mouse_Object, 4, mouse_x, mouse_y);

    int32_t left = self->popup.x - self->popup.width / 2;
    int32_t top = self->popup.y - self->popup.height / 2;

    *slot = self->scroll.shown;

    void *mapper = self->pictures.list.ref.obj;
    VCALL(mapper, 0, slot);

    uint32_t index = *slot;
    VCALL(&self->pictures, 8, index, 0xffffffffu);

    index = *slot;
    uint32_t *counts = (uint32_t *)FIELD(uint32_t, &self->pictures, 0x28);
    counts[index] = 0;

    OwnedPtr *images = (OwnedPtr *)self->pictures.list.images.first;
    index = *slot;
    void *card = images[index].ptr;

    uint32_t hit = VCALL(card, 0x6c, (uint32_t)(*mouse_x - left), (uint32_t)(*mouse_y - top));
    if (hit != 0)
        return (hit & 0xffffff00u) | 1u;

    if (self->kind != LIST_FUSION)
        return 0;

    VCALL(&self->scroll, 0x30);
    return self->scroll.pointed_part == 3;
}

/* the scroll bar is only dragged while the window itself is idle */
GAME_FN(0x43ad50, THISCALL, uint32_t, DuelList_Drag, (DuelList *self)) {
    int32_t fade = self->popup.fade;
    if (fade != 0)
        return fade & 0xffffff00u;

    if (self->popup.done)
        return VCALL(self, POPUP_HIT_TEST);

    VCALL(&self->scroll, 0x34);
    return CALL(Popup_Drag, self);
}

/* Handles a pointer event on the card list: scrolling, picking and unpicking cards, and closing */
GAME_FN(0x43ad90, THISCALL, void, DuelList_HandleInput, (DuelList *list, void *input)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t pos = 0;
    CardView *card;
    int32_t slot;

    /* the event's class has no struct in the headers; 0x04 gets the two coordinates the hit tests read back */
    VCALL(input, 0x04, frame + 0x14, frame + 0x10);

    if ((uint8_t)VCALL(list, POPUP_HIT_TEST) == 0)
        goto cancel;

    int32_t wheel = (int32_t)VCALL(input, 0x44);
    VCALL(input, 0x48);
    if (wheel < 0) {
        if (list->scroll.shown) {
            int32_t value = list->scroll.value;
            list->scroll.value = value + (value < list->scroll.maximum);
        }
        CALL(DuelField_ResetHover);
    } else if (wheel > 0) {
        if (list->scroll.shown) {
            int32_t value = list->scroll.value;
            list->scroll.value = value - (value > list->scroll.minimum);
        }
        CALL(DuelField_ResetHover);
    }

    for (slot = 0; ; slot++) {
        if (slot >= 5)
            goto cancel;
        card = list->slots[slot].obj;
        if (card != NULL) {
            uint32_t x = *(uint32_t *)(frame + 0x14);
            uint32_t y = *(uint32_t *)(frame + 0x10);
            if ((uint8_t)VCALL(card, CARDVIEW_CONTAINS, x, y) != 0)
                break;
        }
    }

    card = list->slots[slot].obj;
    Cursor_CardObject = (uint32_t)card;
    list->selected_slot = slot;
    pos = VCALL(&list->scroll, 0x2c) + (uint32_t)slot;

    int32_t kind = list->kind;
    if (kind <= 6) {
        if (kind < 6)
            goto cancel;
        goto pick_one;              /* every card in the list is the same, pick one */
    }
    if (kind >= 0x28)
        goto pick_one;              /* the lists of names to declare */

    /* a list of cards to number in the order they are wanted */
    if ((int32_t)CALL(Selection_GetNumber, pos) != 0) {
        if ((uint8_t)VCALL(input, 0x2c) != 0 ||
            (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) != 0) {
            int32_t old_number = (int32_t)CALL(Selection_GetNumber, pos);
            CALL(Selection_SetNumber, pos, 0);
            int32_t count = (int32_t)CALL(DuelList_GetCount, list);
            for (int32_t index = 0; index < count; index++) {
                int32_t number = (int32_t)CALL(Selection_GetNumber, (uint32_t)index);
                if (number > old_number) {
                    number = (int32_t)CALL(Selection_GetNumber, (uint32_t)index);
                    CALL(Selection_SetNumber, (uint32_t)index, (uint32_t)(number - 1));
                }
                count = (int32_t)CALL(DuelList_GetCount, list);
            }
            list->unknown_1bc = list->unknown_1bc - 1;
            VCALL(input, 0x18);
            return;
        }
        goto cancel;
    }

    CALL(CardView_EnableHoverGlow);
    if ((uint8_t)VCALL(input, 0x2c) != 0 ||
        (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) != 0) {
        kind = list->kind;
        int32_t wanted = kind - 6;
        if (kind >= 0x17)
            wanted = kind - 0x17;
        card = list->slots[slot].obj;
        card->effect = 1;
        card->effect_timer = 0x100;
        list->unknown_1bc = list->unknown_1bc + 1;
        CALL(Selection_SetNumber, pos, list->unknown_1bc);
        int32_t picked = (int32_t)CALL(Selection_GetCount);
        int32_t needed;
        if (wanted < picked)
            needed = wanted;
        else
            needed = (int32_t)CALL(Selection_GetCount);
        uint32_t shown = list->unknown_1bc;
        if ((int32_t)shown >= needed)
            VCALL(list, DUEL_LIST_CHOOSE, shown);
        VCALL(input, 0x18);
        return;
    }
    goto cancel;

pick_one:
    CALL(CardView_EnableHoverGlow);
    if ((uint8_t)VCALL(input, 0x2c) != 0 ||
        (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) != 0) {
        card = list->slots[slot].obj;
        card->effect = 1;
        card->effect_timer = 0x100;
        VCALL(list, DUEL_LIST_CHOOSE, pos);
        CALL(Selection_Pick, pos);
        list->unknown_1bc = list->unknown_1bc + 1;
        CALL(Selection_SetNumber, pos, list->unknown_1bc);
        VCALL(input, 0x18);
        return;
    }

cancel:
    if ((uint8_t)VCALL(input, 0x34) != 0 ||
        (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CANCEL) != 0) {
        kind = list->kind;
        if (kind <= 5) {
            CALL(Popup_Close, list, 0);
            VCALL(input, 0x18);
            return;
        }
        if (kind > 0x17 && kind < 0x28) {
            uint32_t shown = list->unknown_1bc;
            if (shown != 0) {
                VCALL(list, DUEL_LIST_CHOOSE, shown);
                VCALL(input, 0x18);
            }
        }
    }
}

/* returns 1 if none of the five slot checks reports active, otherwise 0 */
GAME_FN(0x43b0c0, FASTCALL, uint8_t, DuelList_IsIdle, (void *self, uint32_t ctx)) {
    DuelList *list = (DuelList *)self;
    for (int i = 0; i < 5; ++i) {
        void *card = list->slots[i].obj;
        if (card != NULL) {
            uint32_t vtbl = FIELD(uint32_t, card, 0x00);
            uint32_t fn = FIELD(uint32_t, (void *)vtbl, 0x04);
            if ((uint8_t)CALL_FAST(fn, card, ctx) != 0)
                return 0;
        }
    }
    return 1;
}

/* per-frame update: counts frames, handles the four direction keys to move the selection or
 * scroll the list, and refreshes the five shown card objects with their position */
GAME_FN(0x43b0f0, THISCALL, void, DuelList_Update, (DuelList *self)) {
    CALL(Popup_UpdateFade, self);
    if (self->popup.fade != 0) return;

    uint32_t frames = self->frames;
    uint8_t done = self->popup.done;
    self->frames = frames + 1;
    if (done != 0) return;

    uint8_t any_key = 0;
    if (CALL(Keys_IsPressed, Keys_Object, KEY_UP) & 0xff) any_key = 1;
    else if (CALL(Keys_IsPressed, Keys_Object, KEY_LEFT) & 0xff) any_key = 1;
    else if (CALL(Keys_IsPressed, Keys_Object, KEY_DOWN) & 0xff) any_key = 1;
    else if (CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT) & 0xff) any_key = 1;

    if (CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT) & 0xff) {
        if (self->selected_slot == 4) {
            if (self->scroll.shown != 0) {
                int32_t value = self->scroll.value;
                int32_t maximum = self->scroll.maximum;
                self->scroll.value = value + (value < maximum ? 1 : 0);
            }
            CALL(DuelField_ResetHover);
        } else {
            int32_t index = self->selected_slot;
            int32_t last = (int32_t)CALL(DuelList_GetCount, self) - 1;
            if (index < last) {
                self->selected_slot = index + 1;
            }
        }
    }

    if (CALL(Keys_IsPressed, Keys_Object, KEY_LEFT) & 0xff) {
        if (self->selected_slot == 0) {
            if (self->scroll.shown != 0) {
                int32_t value = self->scroll.value;
                int32_t minimum = self->scroll.minimum;
                self->scroll.value = value - (value > minimum ? 1 : 0);
            }
            CALL(DuelField_ResetHover);
        } else {
            self->selected_slot--;
        }
    }

    if (any_key) {
        CALL(DuelList_PointAtSlot, self, self->selected_slot);
    }

    /* the original passes a pointer to its own 8-byte stack local at [esp_after_prologue+4] */
    uint8_t *out_slot = (uint8_t *)guest_frame() + 4;

    for (uint32_t i = 0; i < 5; i++) {
        void *card = self->slots[i].obj;
        if (card == NULL) continue;

        uint32_t *pos = (uint32_t *)CALL(DuelList_GetSlotPos, self, out_slot, i);
        uint32_t x = pos[0];
        uint32_t y = pos[1];
        FIELD(uint32_t, card, 0x3c) = y;
        FIELD(uint32_t, card, 0x38) = x;
        FIELD(uint32_t, card, 0x28) = x;
        FIELD(uint32_t, card, 0x30) = x;
        FIELD(uint8_t, card, 0x22) = 1;
        FIELD(uint32_t, card, 0x2c) = y;
        FIELD(uint32_t, card, 0x34) = y;
    }
}

/* draws the window with up to five cards, each with its marks, attack and defence; while it opens, just its scaled background */
GAME_FN(0x43b280, THISCALL, void, DuelList_Draw, (DuelList *self, Surface *dst))
{
    int i = self->scroll.shown, fade = self->popup.fade;
    if (fade) {
        uint32_t kind = self->kind;
        uint64_t at = CALL64(Place_GetScreenPos, self->player, kind >= LIST_FUSION && kind <= LIST_BANISHED ? kind + 0xb : -1u, 0);
        int px = (int)at, py = (int)(at >> 32);
        fade = self->popup.fade;
        int scale = EASE((fade > 0 ? 0x100 - fade : fade + 0x100) / 2 - 0x80) >> 8;
        int x = (self->popup.x - px) * scale / 256 + px, y = (self->popup.y - py) * scale / 256 + py;
        int size[2] = { self->popup.width * scale / 256, self->popup.height * scale / 256 };
        uint32_t pic = picture(&self->pictures, &i);
        DRAW_FADED(dst, pic, x - size[0] / 2, y - size[1] / 2, scale, 0, size);
        return;
    }
    int x = self->popup.x - self->popup.width / 2, y = self->popup.y - self->popup.height / 2;
    uint32_t pic = picture(&self->pictures, &i);
    CALL_THIS(VIRTUAL(dst, 0x4c), dst, pic, x, y, 0, 0, 0);
    ScrollBar *scroll = &self->scroll;
    CALL_THIS(VIRTUAL(scroll, CONTROL_SET_ORIGIN), scroll, self->popup.x, self->popup.y);
    CALL_THIS(VIRTUAL(scroll, CONTROL_DRAW), scroll, dst);
    uint32_t first_card = CALL_THIS(VIRTUAL(scroll, CONTROL_HIT_TEST), scroll);

    NumberFont text;
    char unused[4];
    text.vtbl = ADDR(NumberFont_Vtable);
    if (!NumberFont_Users++) {
        Layout *font = (Layout *)CALL(Mem_Alloc, 0x8c);
        if (font) {
            CALL(ImageList_Construct, font);
            CALL(Vector_ConstructWithAlloc, &font->name, &unused[0]);
            font->list.vtbl = ADDR(Layout_Vtable);
        }
        NumberFont_Pictures = font;
        CALL(ImageList_LoadGameFile, font, STR(0x5eb7d4, "duel/font/number.txt"));
    }
    text.glyphs = NULL;
    text.columns = 10;
    Layout *marks = &self->mark_pictures;
    for (int n = 0; n < 5; n++) {
        uint32_t *slot = (uint32_t *)&self->slots[n].obj, card = first_card + n;
        if (!*slot) continue;
        int room[2], w, h, *spot = (int *)CALL(DuelList_GetSlotPos, self, room, n), at[2] = { spot[0], spot[1] };
        uint32_t id = CALL(DuelList_GetCard, self, card);
        int flags = CALL(DuelList_GetMark, self, card);
        int mark = self->kind == 0x29 || flags & 0x800 ? 1 : 0;
        pic = picture(marks, &mark);
        PICTURE_SIZE(pic, &w, &h);
        DRAW_PICTURE(dst, pic, at[0] - w / 2, -(h / 2) - CardArt_MiniHeight / 2 + at[1] - 8, 0);
        mark = 2;
        pic = picture(marks, &mark);
        PICTURE_SIZE(pic, &w, &h);
        flags &= ~0x800;
        x = at[0] - (int)CALL(Bits_Count, flags) * w / 2;
        for (int k = 2; flags; k++, flags >>= 1) {
            if (!(flags & 1)) continue;
            int tall = CardArt_MiniHeight;
            mark = k;
            pic = picture(marks, &mark);
            DRAW_PICTURE(dst, pic, x, -(h / 2) - tall / 2 + at[1] - 8, 0);
            x += w;
        }
        /* the byte above the spot the call returns is its face-up bit */
        if (FIELD(uint8_t, CALL(CardView_GetSpot, *slot, &unused[2]), 1) & 0x80 && CALL(Card_IsMonster, id)) {
            text.glyphs = (Surface *)CALL(ImageList_Get, NumberFont_Pictures, 0);
            int width = *(int *)(NumberFont_Pictures->list.names + 4);
            text.columns = width ? width : 10;
            y = CardArt_MiniHeight / 2 + at[1] + 4;
            CALL(NumberFont_DrawDigit, &text, dst, at[0] + 3, y, 10, 0);
            guest_shift(-8);
            uint32_t stat = CALL(Card_Attack, id) & 0xffff;
            guest_shift(8);
            CALL(NumberFont_Draw, &text, dst, at[0] - 3, y, stat, 0, 0);
            guest_shift(-8);
            stat = CALL(Card_Defense, id) & 0xffff;
            guest_shift(8);
            CALL(NumberFont_Draw, &text, dst, at[0] + 0x1b, y, stat, 0, 0);
        }
        CALL_THIS(VIRTUAL(*slot, CARDVIEW_SET_CARD), *slot, id);
        ((CardView *)*slot)->spot.word = (((CardView *)*slot)->spot.word & ~0x3fc0) | (card << 6 & 0x3fc0);
        ((CardView *)*slot)->visible = 1;
        CALL_THIS(VIRTUAL(*slot, CARDVIEW_DRAW), *slot, dst);
        ((CardView *)*slot)->visible = 0;
        if ((int)CALL(DuelList_GetCount, self) <= 1) continue;
        int kind = self->kind;
        if (kind <= 6 || kind >= 0x28 || !CALL(Selection_GetNumber, card)) continue;
        mark = 7;
        text.glyphs = (Surface *)picture(NumberFont_Pictures, &mark);
        int width = *(int *)(NumberFont_Pictures->list.names + 0x3c);
        text.columns = width ? width : 10;
        guest_shift(-8);
        uint32_t order = CALL(Selection_GetNumber, card);
        guest_shift(8);
        CALL(NumberFont_DrawCentered, &text, dst, at[0], at[1], order, 0, 0);
    }
    text.vtbl = ADDR(NumberFont_Vtable);
    if (!--NumberFont_Users) {
        Layout *font = NumberFont_Pictures;
        if (font) {
            CALL_THIS(VIRTUAL(font, IMAGELIST_DELETE), font, 1);
            NumberFont_Pictures = NULL;
        }
    }
}
