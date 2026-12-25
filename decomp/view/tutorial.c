/* Tutorial layer and spotlight over the duel */
#include "../types/card_info.h"
#include "../types/game.h"
#include "../pixels.h"
#include "../types/tutorial.h"

/* constructor: builds the ScreenObject base and clears both flags */
GAME_FN(0x48d0d0, THISCALL, void *, Spotlight_Construct, (Spotlight *self)) {
    CALL(ScreenObject_Construct, self, 2);
    self->object.vtbl = ADDR(Spotlight_Vtable);
    self->wanted = 0;
    self->shown = 0;
    return self;
}

typedef struct SpotlightPoint {
    uint32_t x;
    uint32_t y;
} SpotlightPoint;

/* the part of the DuelTransition object this touches; its layout is not worked out yet */
typedef struct DuelTransitionRect {
    uint8_t unknown_00[4];      /* 0x00 */
    uint8_t unknown_04;         /* 0x04  shown, checked for 0 */
    uint8_t unknown_05;         /* 0x05  set to 1 */
    uint8_t unknown_06[2];      /* 0x06 */
    uint32_t unknown_08;        /* 0x08  set to 5 */
    uint8_t unknown_0c[4];      /* 0x0c */
    uint32_t unknown_10;        /* 0x10  set to 0x20 */
    uint32_t left;              /* 0x14 */
    uint32_t top;               /* 0x18 */
    uint32_t right;             /* 0x1c */
    uint32_t bottom;            /* 0x20 */
} DuelTransitionRect;

/* gives the transition the rectangle to keep bright and latches state 5 if it is idle */
GAME_FN(0x48d0f0, THISCALL, void, Spotlight_ShowRect, (Spotlight *self, SpotlightPoint *top_left, SpotlightPoint *bottom_right)) {
    uint32_t top_y = top_left->y;
    DuelTransitionRect *transition = (DuelTransitionRect *)DuelTransition_Instance;
    if (transition != NULL) {
        transition->left = top_left->x;
        transition = (DuelTransitionRect *)DuelTransition_Instance;
        transition->top = top_y;
        if (bottom_right != NULL) {
            transition = (DuelTransitionRect *)DuelTransition_Instance;
            transition->right = bottom_right->x;
            transition = (DuelTransitionRect *)DuelTransition_Instance;
            transition->bottom = bottom_right->y;
        } else {
            transition = (DuelTransitionRect *)DuelTransition_Instance;
            transition->right = 0;
            transition = (DuelTransitionRect *)DuelTransition_Instance;
            transition->bottom = 0;
        }
        transition = (DuelTransitionRect *)DuelTransition_Instance;
        if (transition != NULL && transition->unknown_04 == 0) {
            transition->unknown_05 = 1;
            transition = (DuelTransitionRect *)DuelTransition_Instance;
            transition->unknown_08 = 5;
            transition = (DuelTransitionRect *)DuelTransition_Instance;
            transition->unknown_10 = 0x20;
            self->wanted = 1;
            return;
        }
    }
    self->wanted = 1;
}

/* gives the transition a circle to keep bright and starts state 4 when it is idle */
GAME_FN(0x48d190, THISCALL, uint32_t, Spotlight_ShowCircle, (Spotlight *self, SpotlightPoint *center, uint32_t radius)) {
    uint32_t y = center->y;
    uint32_t x;
    uint8_t *transition = (uint8_t *)DuelTransition_Instance;
    if (transition == NULL) {
        self->wanted = 1;
        return (uint32_t)center;
    }
    x = center->x;
    FIELD(uint32_t, transition, 0x14) = x;
    transition = (uint8_t *)DuelTransition_Instance;
    FIELD(uint32_t, transition, 0x18) = y;
    transition = (uint8_t *)DuelTransition_Instance;
    FIELD(uint32_t, transition, 0x1c) = radius;
    transition = (uint8_t *)DuelTransition_Instance;
    FIELD(uint32_t, transition, 0x20) = radius;
    transition = (uint8_t *)DuelTransition_Instance;
    if (transition == NULL) {
        self->wanted = 1;
        return 0;
    }
    if (FIELD(uint8_t, transition, 4) != 0) {
        self->wanted = 1;
        return (uint32_t)transition;
    }
    FIELD(uint8_t, transition, 5) = 1;
    transition = (uint8_t *)DuelTransition_Instance;
    FIELD(uint32_t, transition, 8) = 4;
    transition = (uint8_t *)DuelTransition_Instance;
    FIELD(uint32_t, transition, 0x10) = 0x20;
    self->wanted = 1;
    return (uint32_t)transition;
}

/* stops the transition from keeping a hole bright and clears this spotlight's flag */
GAME_FN(0x48d230, THISCALL, void, Spotlight_Hide, (Spotlight *self)) {
    uint8_t *transition = (uint8_t *)(uintptr_t)DuelTransition_Instance;
    if (transition != NULL) {
        FIELD(uint8_t, transition, 5) = 0;
    }
    self->wanted = 0;
}

/* whether the transition is currently keeping something bright */
GAME_FN(0x48d250, CDECLCALL, uint32_t, Spotlight_IsShown, (void)) {
    return FIELD(uint8_t, (uint8_t *)DuelTransition_Instance, 0x0c) != 0;
}

/* draws the dimming layer once the duel transition is ready, creating its surface on first use */
GAME_FN(0x48d260, THISCALL, void, Spotlight_Draw, (Spotlight *self, uint32_t *drawer)) {
    if (self->shown != 0) {
        uint8_t *transition = (uint8_t *)DuelTransition_Instance;

        if (FIELD(uint8_t, transition, 4) == 1 && FIELD(uint32_t, transition, 0xc) == 0x100) {
            Game *game = Game_Instance;
            SharedRef *layer = &game->stage.layers[2];

            if (layer->obj == NULL) {
                uint32_t made = CALL(Surface_MakeNew);

                VCALL(layer, 4);
                if (made != 0) {
                    layer->obj = (void *)made;
                    layer->next = layer->prev = layer;
                }
                Surface *surface = (Surface *)layer->obj;
                VCALL(surface, SURFACE_CREATE_CLEARED, 800, 600, 0);
                surface = (Surface *)layer->obj;
                surface->keep_pixels = 1;
            }
            Surface *surface = (Surface *)layer->obj;
            VCALL(drawer, SCREEN_OBJECT_DRAW, surface, 0, 0, 0, 0, 0);
        }
    }
    self->shown = self->wanted;
}

/* constructor: builds the subobjects, then loads tutorial/back.txt under Mege/y/ */
GAME_FN(0x48d320, THISCALL, uint32_t, Tutorial_Construct, (Tutorial *self)) {
    uint32_t backBuf[4];
    uint32_t dirBuf[4];
    uint32_t pathBuf[4];
    uint8_t *backArg = (uint8_t *)backBuf;
    uint8_t *dirArg = (uint8_t *)dirBuf;
    uint8_t emptyAlloc1 = ORIG_STACK(uint8_t, 0x12);
    uint8_t emptyAlloc2 = ORIG_STACK(uint8_t, 0x13);
    Layout *back;
    uint32_t madeBack, madeDir;

    CALL(ScreenObject_Construct, self, 0xb);

    back = &self->back;
    CALL(ImageList_ConstructBase, &back->list);
    CALL(Vector_Construct, &back->list.images);

    back->list.vtbl = ADDR(ImageList_Vtable);
    back->list.has_load_options = 0;
    back->list.load_option_c = 0;
    back->list.load_option_b = 0;
    back->list.load_option_a = 0;
    back->name.alloc = emptyAlloc1;
    CALL(String_Tidy, &back->name, 0);
    back->list.vtbl = ADDR(Layout_Vtable);

    CALL(TutorialBustUp_Construct, &self->bust_up, 0);
    CALL(Balloon_Construct, &self->balloon);
    CALL(Spotlight_Construct, &self->spotlight);

    self->object.vtbl = ADDR(Tutorial_Vtable);
    self->lock = 0;

    uint32_t event = CALL(Replay_GetEvent);
    if (*(uint16_t *)event == 0x100) {
        uint32_t lockEvent = CALL(Replay_GetEvent);
        uint32_t lockValue = *(uint16_t *)(lockEvent + 2);
        CALL(Tutorial_SetLock, self, lockValue);
    }

    self->unknown_18 = 0;
    self->allowed_places = 0;

    madeBack = CALL(String_Construct, backArg, STR(0x5ec84c, "tutorial/back.txt"), (uint32_t)&emptyAlloc1);
    madeDir = CALL(String_Construct, dirArg, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&emptyAlloc2);

    CALL(String_Concat, (uint32_t)pathBuf, madeDir, madeBack);

    {
        uint32_t vtable = back->list.vtbl;
        uint32_t load = *(uint32_t *)vtable;
        CALL_THIS(load, back, pathBuf[0], pathBuf[1], pathBuf[2], pathBuf[3]);
    }

    CALL(String_Tidy, dirArg, 1);
    CALL(String_Tidy, backArg, 1);

    self->object.layer = 0xffffff00;
    FIELD(uint32_t, &self->balloon, 0x08) = 4;
    self->bust_up.object.groups = 4;

    return (uint32_t)self;
}

GAME_DELETE(0x48d4a0, Tutorial_Delete, Tutorial_Destruct)

/* the first step of a layout's destructor */
static inline void Layout_Unload(Layout *layout) {
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
}

/* lets go of a name's text */
static inline void Name_Release(char *text) {
    if (!text) return;
    uint8_t users = text[-1];
    if (users == 0 || users == 0xff) CALL(Mem_Free, text - 1);
    else text[-1] = users - 1;
}

GAME_FN(0x48d4c0, THISCALL, uint32_t, Tutorial_Destruct, (Tutorial *self)) {
    CALL(ScreenObject_Destruct, &self->spotlight);

    TextLayoutRef *text = (TextLayoutRef *)self->balloon.text_layout;
    text->layout.vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, &text->layout);
    text->layout.vtbl = ADDR(BaseRef_Vtable);
    text->vtbl = ADDR(TextLayoutRef_BaseVtable);
    Layout *pictures = &self->balloon.pictures;
    CALL(String_Tidy, &pictures->name, 1);
    Layout_Unload(pictures);
    CALL(OwnVec_DeleteAll, &pictures->list.images);
    CALL(OwnVec_Clear, &pictures->list.images);
    CALL(AssetList_Destruct, pictures);
    CALL(ScreenObject_Destruct, &self->balloon);

    pictures = &self->bust_up.pictures;
    CALL(String_Tidy, &pictures->name, 1);
    Layout_Unload(pictures);
    CALL(OwnVec_Erase, &pictures->list.images, pictures->list.images.first, pictures->list.images.last);
    CALL(OwnVec_Clear, &pictures->list.images);
    CALL(AssetList_Destruct, pictures);
    CALL(ScreenObject_Destruct, &self->bust_up);

    Name_Release(self->back.name.text);
    String_Reset(&self->back.name);
    Layout_Unload(&self->back);
    CALL(OwnVec_DeleteAll, &self->back.list.images);
    CALL(OwnVec_Clear, &self->back.list.images);
    CALL(AssetList_Destruct, &self->back);
    return CALL(ScreenObject_Destruct, self);
}

/* the duel field is drawn with mask 8 while locked, mask 1 when the player may act again */
GAME_FN(0x48d6a0, THISCALL, void, Tutorial_SetLock, (Tutorial *self, uint32_t value)) {
    self->lock = value;
    if (value == 0) {
        CALL(DuelField_SetDrawMask, 1);
        return;
    }
    CALL(DuelField_SetDrawMask, 8);
}

/* composite check over the balloon, bust-up and spotlight; the first check forwards the incoming EDX argument */
GAME_FN(0x48d6d0, FASTCALL, uint32_t, Tutorial_IsBusy, (Tutorial *self, uint32_t arg)) {
    uint8_t *sub = (uint8_t *)&self->balloon;
    uint32_t *vtbl = *(uint32_t **)sub;
    if ((uint8_t)CALL_FAST(vtbl[1], sub, arg) != 0) return 1;

    sub = (uint8_t *)&self->bust_up;
    vtbl = *(uint32_t **)sub;
    if ((uint8_t)CALL_FAST(vtbl[1], sub, (uint32_t)vtbl) != 0) return 1;

    sub = (uint8_t *)&self->spotlight;
    vtbl = *(uint32_t **)sub;
    if ((uint8_t)CALL_THIS(vtbl[1], sub) != 0) return 1;

    return 0;
}

/* Once a frame during a lesson: the talker's mouth, the balloon's side, and the pointing hand on the card the lesson
 * wants picked */
GAME_FN(0x48d720, THISCALL, uint32_t, Tutorial_Update, (Tutorial *self)) {
    volatile Tutorial *tutorial = self;   /* every field is read afresh */
    /* on the original's stack */
    uint8_t *frame = (uint8_t *)guest_frame();

    void *text = self->balloon.text_layout;
    uint32_t text_done = *(volatile uint32_t *)(*(volatile uint32_t *)text + 0x14);
    uint32_t done = CALL_THIS(text_done, text);
    self->bust_up.unknown_24 = (uint8_t)done == 0;

    if ((int32_t)tutorial->balloon.unknown_c0 < 4) {
        int32_t code = -1;
        if (tutorial->bust_up.shown) {
            int32_t high = (int32_t)tutorial->balloon.y < 300;
            code = high + tutorial->bust_up.side * 2;
        }
        tutorial->balloon.unknown_c0 = code;
    }

    uint32_t card = Cursor_CardObject;
    if (card != 0) {
        if (tutorial->allowed_places != 0) {
            volatile CardSpot *found = (volatile CardSpot *)(uintptr_t)CALL(CardView_GetSpot, card, (CardSpot *)(frame + 0xc));
            FIELD(volatile uint16_t, frame, 0xc) = found->word;
            uint32_t word = FIELD(volatile uint32_t, frame, 0xc) & 0xffff;
            /* the card's place in the answer mask: its index, place and player */
            uint32_t answer = ((word >> 6) & 0xff) + ((word >> 1) & 0x1f) + ((word & 1) << 4);
            if (tutorial->allowed_places & (1u << (answer & 31))) {
                CardView_HoverGlow = 1;
                if (CALL(Input_HasConfirm) != 0) {
                    CALL(Dialog_SetAnswer, answer);
                    tutorial->allowed_places = 0;
                }
            }
        }
        if (tutorial->unknown_18 != 0) {
            volatile CardSpot *found = (volatile CardSpot *)(uintptr_t)CALL(CardView_GetSpot, card, (CardSpot *)(frame + 0xc));
            if (((found->word ^ FIELD(volatile uint16_t, self, 0x10)) & 0x3fff) == 0) {
                uint32_t object = Pointer_Object;
                CardView_HoverGlow = 1;
                FIELD(volatile uint32_t, object, 0x108) = tutorial->unknown_18;
                FIELD(volatile uint8_t, object, 0x10c) = 1;
                return object;
            }
        }
    }

    uint32_t object = Pointer_Object;
    FIELD(volatile uint32_t, object, 0x108) = 0;
    FIELD(volatile uint8_t, object, 0x10c) = 1;
    return object;
}

/* picks the current balloon entry and draws its picture, but only while the lock is set and no transition runs */
GAME_FN(0x48d870, THISCALL, uint32_t, Tutorial_Draw, (Tutorial *self, Surface *surface)) {
    uint32_t lock = self->lock;
    if (lock == 0) {
        return lock;
    }
    uint8_t *transition = (uint8_t *)(uintptr_t)DuelTransition_Instance;
    if (transition[4] != 0 || FIELD(uint32_t, transition, 0xc) != 0) {
        return lock;
    }

    /* the helper fills this slot with which entry to draw */
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 4);
    *slot = lock - 1;

    void *helper = self->back.list.ref.obj;
    uint32_t *helper_vtbl = *(uint32_t **)helper;
    CALL_THIS(helper_vtbl[0], helper, slot);

    uint32_t chosen = *slot;
    uint32_t back_vtbl = FIELD(uint32_t, self, 0x20);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)back_vtbl, 8), (uint8_t *)self + 0x20, chosen, 0xffffffff);

    uint32_t *entries = (uint32_t *)(uintptr_t)FIELD(uint32_t, self, 0x48);
    entries[*slot] = 0;

    OwnedPtr *images = (OwnedPtr *)self->back.list.images.first;
    void *image = images[*slot].ptr;
    return VCALL(surface, SURFACE_DRAW, image, 0, 0, 0, 0, 0);
}
