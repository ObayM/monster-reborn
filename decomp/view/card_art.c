/* Loading and keeping a card's pictures */
#include "../types/asset_list.h"
#include "../types/card_view.h"
#include "../pictures.h"

static uint32_t TextLength(const char *s) {
    uint32_t n = 0;
    while (s[n] != '\0') n++;
    return n;
}

static void CopyBytes(uint8_t *dst, const uint8_t *src, uint32_t n) {
    volatile uint8_t *d = dst;
    while (n != 0) {
        *d = *src;
        d++;
        src++;
        n--;
    }
}

/* The first user loads the two lists of card pictures and notes how big their first pictures are. */
GAME_FN(0x418560, THISCALL, CardArt *, CardArt_ConstructBase, (CardArt *self)) {
    uint8_t alloc;
    uint32_t words[4];
    String *name = (String *)words;
    uint32_t index, mini_index;

    self->vtbl = ADDR(CardArt_Vtable);
    uint32_t users = CardArt_Users;
    CardArt_Users = users + 1;

    if (users == 0) {
        Layout *full = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (full != NULL) {
            CALL(ImageList_ConstructBase, full);
            CALL(Vector_Construct, &full->list.images);
            full->list.vtbl = ADDR(ImageList_Vtable);
            full->list.has_load_options = 0;
            full->list.load_option_c = 0;
            full->list.load_option_b = 0;
            full->list.load_option_a = 0;
            alloc = ORIG_STACK(uint8_t, 0x13);
            full->name.alloc = alloc;
            CALL(String_Tidy, &full->name, 0);
            full->list.vtbl = ADDR(Layout_Vtable);
        }
        CardArt_FullList = full;

        Layout *mini = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (mini != NULL) {
            CALL(ImageList_ConstructBase, mini);
            CALL(Vector_Construct, &mini->list.images);
            mini->list.vtbl = ADDR(ImageList_Vtable);
            mini->list.has_load_options = 0;
            mini->list.load_option_c = 0;
            mini->list.load_option_b = 0;
            mini->list.load_option_a = 0;
            alloc = ORIG_STACK(uint8_t, 0x13);
            CALL(Vector_ConstructWithAlloc, &mini->name, &alloc);
            mini->list.vtbl = ADDR(Layout_Vtable);
        }

        alloc = ORIG_STACK(uint8_t, 0x13);
        CardArt_MiniList = mini;

        words[0] = 0;
        words[1] = 0;
        words[2] = 0;
        words[3] = 0;
        name->alloc = alloc;
        CALL(String_Tidy, name, 0);
        const char *full_path = (const char *)STR(0x5eb89c, "Mege/card/list_card.txt");
        uint32_t full_length = TextLength(full_path);
        if ((uint8_t)CALL(String_Reserve, name, full_length, 1)) {
            char *text = name->text;
            CopyBytes((uint8_t *)text, (const uint8_t *)full_path, full_length);
            text[full_length] = 0;
            name->length = full_length;
        }
        VCALL(CardArt_FullList, ASSETLIST_LOAD_FROM_FILE, words[0], words[1], words[2], words[3]);

        alloc = ORIG_STACK(uint8_t, 0x13);
        name->alloc = alloc;
        CALL(String_Tidy, name, 0);
        const char *mini_path = (const char *)STR(0x5eb884, "Mege/mini/list_card.txt");
        uint32_t mini_length = TextLength(mini_path);
        if ((uint8_t)CALL(String_Reserve, name, mini_length, 1)) {
            char *text = name->text;
            CopyBytes((uint8_t *)text, (const uint8_t *)mini_path, mini_length);
            text[mini_length] = 0;
            name->length = mini_length;
        }
        VCALL(CardArt_MiniList, ASSETLIST_LOAD_FROM_FILE, words[0], words[1], words[2], words[3]);

        index = 0;
        Layout *full_list = CardArt_FullList;
        VCALL(full_list->list.ref.obj, 0, &index);
        VCALL(full_list, ASSETLIST_USE, index, 0xffffffff);
        FIELD(uint32_t *, full_list, 0x28)[index] = 0;
        void *full_first = ((OwnedPtr *)full_list->list.images.first)[index].ptr;
        VCALL(full_first, SURFACE_GET_SIZE, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));

        mini_index = 0;
        Layout *mini_list = CardArt_MiniList;
        VCALL(mini_list->list.ref.obj, 0, &mini_index);
        VCALL(mini_list, ASSETLIST_USE, mini_index, 0xffffffff);
        FIELD(uint32_t *, mini_list, 0x28)[mini_index] = 0;
        void *mini_first = ((OwnedPtr *)mini_list->list.images.first)[mini_index].ptr;
        VCALL(mini_first, SURFACE_GET_SIZE, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));
    }

    return self;
}

/* decrements a global reference count and releases two cached objects when it reaches zero */
GAME_FN(0x4187f0, THISCALL, void, CardArt_DestructBase, (uint32_t *self))
{
    *self = ADDR(CardArt_Vtable);
    uint32_t count = CardArt_Users - 1;
    CardArt_Users = count;
    if (count != 0)
        return;

    Layout *list = CardArt_FullList;
    if (list) {
        VCALL(list, IMAGELIST_DELETE, 1);
        CardArt_FullList = NULL;
    }

    list = CardArt_MiniList;
    if (list) {
        VCALL(list, IMAGELIST_DELETE, 1);
        CardArt_MiniList = NULL;
    }
}

/* resets the vtable, drops a reference count and destroys two globals when it reaches zero */
GAME_FN(0x418840, THISCALL, uint32_t *, CardArt_DeleteBase, (uint32_t *self, uint32_t flags)) {
    self[0] = ADDR(CardArt_Vtable);

    if (--CardArt_Users == 0) {
        if (CardArt_FullList) {
            VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        if (CardArt_MiniList) {
            VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }

    if (flags & 1) {
        CALL(Mem_Free, self);
    }

    return self;
}

GAME_EMPTY_INIT(0x41ed50, CardPicture_StaticInit)

/* Sizes the picture from the card list while it has no pixels yet, and redraws it when marked dirty */
GAME_FN(0x41ed80, THISCALL, uint32_t, CardPicture_Prepare, (CardPicture *self)) {
    uint32_t height, card, width;
    if (self->surface.format == 0) {
        ImageList *list = self->list;
        card = self->card;
        VCALL(list->ref.obj, 0, &card);
        VCALL(list, ASSETLIST_USE, card, 0xffffffff);
        ((int32_t *)((AssetList *)list)->age.data)[card] = 0;
        {
            void *source = ((OwnedPtr *)list->images.first)[card].ptr;
            VCALL(source, SURFACE_GET_SIZE, &width, &height);
        }
        if (self->scale != 0) {
            width = WIN32(MulDiv, width, self->scale, 0x10000);
            height = WIN32(MulDiv, height, self->scale, 0x10000);
        }
        uint32_t scaled_height = height;
        /* lying sideways unless the angle is a multiple of half a turn */
        if (self->angle % 180 == 0)
            VCALL(self, SURFACE_CREATE_CLEARED, width, scaled_height, 0);
        else
            VCALL(self, SURFACE_CREATE_CLEARED, scaled_height, width, 0);
    }
    if (self->dirty != 0) {
        ImageList *list = self->list;
        uint32_t card = self->card;
        self->dirty = 0;
        VCALL(list->ref.obj, 0, &card);
        VCALL(list, ASSETLIST_USE, card, 0xffffffff);
        ((int32_t *)((AssetList *)list)->age.data)[card] = 0;
        void *source = ((OwnedPtr *)list->images.first)[card].ptr;
        CALL(Sprite_DrawRotated, self, source, 0, 0, self->angle, self->scale);
    }
    return (uint32_t)self;
}

static uint32_t LoadU32(uint32_t addr) {
    return *(volatile uint32_t *)(uintptr_t)addr;
}

static void StoreU32(uint32_t addr, uint32_t value) {
    *(volatile uint32_t *)(uintptr_t)addr = value;
}

/* inline SharedRef release with vtable resets; volatile accesses preserve unaligned overlap semantics */
static void InlineSharedRefRelease(uint32_t p) {
    StoreU32(p, ADDR(CardPictureRef_Vtable));
    uint32_t next = LoadU32(p + 8);

    if (next != 0) {
        if (next == p) {
            uint32_t obj = LoadU32(p + 4);
            if (obj != 0) {
                uint32_t vtbl = LoadU32(obj);
                uint32_t fn = LoadU32(vtbl);
                CALL_THIS(fn, obj, 1);
            }
        } else {
            uint32_t prev = LoadU32(p + 0xc);
            StoreU32(next + 0xc, prev);

            uint32_t prev2 = LoadU32(p + 0xc);
            uint32_t next2 = LoadU32(p + 8);
            StoreU32(prev2 + 8, next2);
        }
        StoreU32(p + 0xc, 0);
        StoreU32(p + 8, 0);
    }

    StoreU32(p + 4, 0);
    StoreU32(p, ADDR(BaseRef_Vtable));
}

/* destructor of an object containing four shared refs and one ref released through SharedRef_Release */
GAME_FN(0x41eed0, THISCALL, void, CardArt_Destruct, (uint32_t *self)) {
    uint32_t base = (uint32_t)(uintptr_t)self;
    uint32_t id = LoadU32(base + 4);

    if ((int32_t)id >= 0) {
        uint32_t obj = (uint32_t)CardArt_FullList;
        uint32_t vtbl = LoadU32(obj);
        uint32_t fn = LoadU32(vtbl + 0xc);
        CALL_THIS(fn, obj, id);

        id = LoadU32(base + 4);
        obj = (uint32_t)CardArt_MiniList;
        vtbl = LoadU32(obj);
        fn = LoadU32(vtbl + 0xc);
        CALL_THIS(fn, obj, id);
    }

    InlineSharedRefRelease(base + 0x48);
    InlineSharedRefRelease(base + 0x38);
    InlineSharedRefRelease(base + 0x28);
    InlineSharedRefRelease(base + 0x18);

    StoreU32(base + 8, ADDR(CardPictureRef_Vtable));
    CALL(SharedRef_Release, base + 8);
    StoreU32(base + 8, ADDR(BaseRef_Vtable));

    StoreU32(base, ADDR(CardArt_Vtable));

    uint32_t count = CardArt_Users - 1;
    CardArt_Users = count;

    if (count == 0) {
        uint32_t obj = (uint32_t)CardArt_FullList;
        if (obj != 0) {
            uint32_t vtbl = LoadU32(obj);
            uint32_t fn = LoadU32(vtbl + 0x34);
            CALL_THIS(fn, obj, 1);
            CardArt_FullList = (Layout *)(0);
        }

        obj = (uint32_t)CardArt_MiniList;
        if (obj != 0) {
            uint32_t vtbl = LoadU32(obj);
            uint32_t fn = LoadU32(vtbl + 0x34);
            CALL_THIS(fn, obj, 1);
            CardArt_MiniList = (Layout *)(0);
        }
    }
}

/* sets the current card on a CardArt, releasing the old pictures and telling the five refs */
GAME_FN(0x41f0c0, THISCALL, void, CardArt_SetCard, (CardArt *self, int32_t card)) {
    int32_t current = self->card;
    if (current == card) return;

    if (current >= 0) {
        VCALL(CardArt_FullList, 0x0c, current);
        VCALL(CardArt_MiniList, 0x0c, self->card);
    }

    self->card = card;
    VCALL(&self->field_turned[0], 4);
    VCALL(&self->field_turned[1], 4);
    VCALL(&self->field_turned[2], 4);
    VCALL(&self->hand, 4);
    VCALL(&self->hand_turned, 4);
}

/* Builds the hand picture on first use, turned half around for card 0xb4, then gets it ready to draw */
GAME_FN(0x41f130, THISCALL, uint32_t, CardArt_GetHandPicture, (CardArt *self, int32_t id)) {
    if (id == 0xb4) {
        if (self->hand_turned.obj == NULL) {
            CardPicture *picture = (CardPicture *)CALL(Mem_Alloc, sizeof(CardPicture));
            if (picture != NULL) {
                int32_t card = self->card;
                ImageList *list = (ImageList *)CardArt_FullList;
                CALL(Surface_Construct, &picture->surface);
                picture->angle = 0xb4;
                picture->scale = 0x8000;
                picture->dirty = 1;
                picture->list = list;
                picture->card = card;
                picture->surface.vtbl = ADDR(CardPicture_Vtable);
            }
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)self->hand_turned.vtbl, 4), &self->hand_turned);
            if (picture != NULL) {
                self->hand_turned.obj = picture;
                self->hand_turned.prev = &self->hand_turned;
                self->hand_turned.next = &self->hand_turned;
            }
        }
        return CALL(CardPicture_Prepare, self->hand_turned.obj);
    } else {
        if (self->hand.obj == NULL) {
            CardPicture *picture = (CardPicture *)CALL(Mem_Alloc, sizeof(CardPicture));
            if (picture != NULL) {
                int32_t card = self->card;
                ImageList *list = (ImageList *)CardArt_FullList;
                CALL(Surface_Construct, &picture->surface);
                picture->angle = 0;
                picture->scale = 0x8000;
                picture->dirty = 1;
                picture->list = list;
                picture->card = card;
                picture->surface.vtbl = ADDR(CardPicture_Vtable);
            }
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)self->hand.vtbl, 4), &self->hand);
            if (picture != NULL) {
                self->hand.obj = picture;
                self->hand.prev = &self->hand;
                self->hand.next = &self->hand;
            }
        }
        return CALL(CardPicture_Prepare, self->hand.obj);
    }
}

/* Flags the picture as needing to be drawn again */
GAME_FN(0x41f2a0, THISCALL, uint32_t, CardPicture_MarkDirty, (CardPicture *self)) {
    self->dirty = 1;
    return 0;
}

/* Scalar deleting destructor: destroys the picture, then frees it when asked to */
GAME_FN(0x41f2b0, THISCALL, uint32_t, CardPicture_Delete, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x41f2d0, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}

/* makes the turned picture the slot holds, if there is none yet */
static void FieldPicture_Create(CardArt *self, SharedRef *slot, int32_t angle) {
    if (slot->obj == NULL) {
        CardPicture *picture = (CardPicture *)CALL(Mem_Alloc, sizeof(CardPicture));
        if (picture != NULL) {
            uint32_t card = FIELD(uint32_t, self, 4);
            ImageList *list = &CardArt_MiniList->list;
            CALL(Surface_Construct, &picture->surface);
            picture->angle = angle;
            picture->scale = 0;
            picture->dirty = 1;
            picture->list = list;
            picture->card = card;
            picture->surface.vtbl = ADDR(CardPicture_Vtable);
        }
        VCALL(slot, 4);
        if (picture != NULL) {
            slot->obj = picture;
            slot->prev = slot;
            slot->next = slot;
        }
    }
}

/* The card as it lies on the field, turned by the angle in degrees. Without 90, 180 or 270 it is the small picture. */
GAME_FN(0x41f2e0, THISCALL, uint32_t, CardArt_GetFieldPicture, (CardArt *self, int32_t angle)) {
    switch (angle) {
    case 90:
        FieldPicture_Create(self, &self->field_turned[0], 90);
        return CALL(CardPicture_Prepare, self->field_turned[0].obj);
    case 180:
        FieldPicture_Create(self, &self->field_turned[1], 180);
        return CALL(CardPicture_Prepare, self->field_turned[1].obj);
    case 270:
        FieldPicture_Create(self, &self->field_turned[2], 270);
        return CALL(CardPicture_Prepare, self->field_turned[2].obj);
    }
    return CALL(ImageList_Get, CardArt_MiniList, self->card);
}
