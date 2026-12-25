/* Releases of pointers to queued items */
#include "../types/card_info.h"
#include "../types/game_file.h"
#include "../types/lan_screen.h"
#include "../types/scene_stack.h"

GAME_REF_DESTRUCT(0x40c240, SharedRef_DestructEffect, EffectRef_Vtable, VCALL(obj, 0, 1))

/* sets the vtable pointer of an object */
GAME_FN(0x40c2c0, THISCALL, void, SharedRef_DestructBase, (void *self)) {
    ((SharedRef *)self)->vtbl = ADDR(BaseRef_Vtable);
}

/* sets this object's vtable and, if the low bit of the flag is set, frees the object */
GAME_FN(0x40c2d0, THISCALL, uint32_t, SharedRef_DeleteBase, (void *self, uint32_t flags)) {
    ((SharedRef *)self)->vtbl = ADDR(BaseRef_Vtable);
    if ((uint8_t)flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}

GAME_DELETE(0x40c2f0, SharedRef_DeleteEffect, SharedRef_DestructEffect)
GAME_DELETE(0x40c310, SharedRef_DeleteCardView, SharedRef_DestructCardView)

GAME_REF_DESTRUCT(0x40c330, SharedRef_DestructCardView, CardViewRef_Vtable, VCALL(obj, 0, 1))

GAME_REF_CONSTRUCT(0x40c3b0, SharedRef_InitEffect, EffectRef_Vtable)

/* fills count fresh shared references, all pointing at the same object */
GAME_FN(0x40c890, STDCALL, void, SharedRef_FillEffect, (SharedRef *node, uint32_t count, uint32_t obj)) {
    for (uint32_t i = count; i != 0; i--) {
        CALL(SharedRef_CopyEffect, node, obj);
        node += 1;
    }
}

/* links a node into the circular list of another node (or makes it a standalone list head), copying the owner pointer; returns the node */
GAME_FN(0x40c8c0, CDECLCALL, uint32_t, SharedRef_CopyEffect, (SharedRef *node, SharedRef *other)) {
    if (node == NULL) {
        return 0;
    }
    node->vtbl = ADDR(EffectRef_Vtable);
    if (other->next != NULL) {
        node->next = other;
        node->prev = other->prev;
        other->prev->next = node;
        other->prev = node;
    } else {
        node->next = NULL;
        node->prev = NULL;
    }
    node->obj = other->obj;
    return (uint32_t)node;
}

/* releases a shared reference: unlinks from the ring or deletes the sole object, then switches vtables.
 * Every access stays volatile so the reads and writes happen exactly once, in this order. */
GAME_FN(0x40ea20, THISCALL, void, SharedRef_DestructImage, (SharedRef *self)) {
    volatile SharedRef *ref = self;
    ref->vtbl = ADDR(ImageRef_Vtable);
    SharedRef *next = ref->next;
    if (next) {
        if (next == self) {
            void *obj = ref->obj;
            if (obj) {
                uint32_t vtbl = *(volatile uint32_t *)obj;
                CALL_THIS(*(volatile uint32_t *)(vtbl + 0x04), obj, 1);
            }
        } else {
            SharedRef *prev = ref->prev;
            next->prev = prev;
            prev = ref->prev;
            next = ref->next;
            prev->next = next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);
}

GAME_REF_RELEASE(0x40eaa0, SharedRef_ResetImage, VCALL(obj, 4, 1))

GAME_DELETE(0x40eb10, SharedRef_DeleteImage, SharedRef_DestructImage)

/* clears an OwnedPtr's ownership flag and pointer, returning the old pointer */
GAME_FN(0x40f060, THISCALL, uint32_t, OwnedPtr_Detach, (OwnedPtr *self)) {
    uint32_t old_ptr = (uint32_t)self->ptr;
    self->owns = 0;
    self->ptr = NULL;
    return old_ptr;
}

GAME_EMPTY_INIT(0x40f070, OwnedPtr_StaticInit)

/* scalar-deleting destructor: releases the owned object if there is one, optionally frees self */
GAME_FN(0x40f0a0, THISCALL, void *, OwnedPtr_Delete, (OwnedPtr *self, uint32_t flags)) {
    if (self->owns != 0 && self->ptr != NULL) {
        CALL_THIS(*(uint32_t *)*(uint32_t *)self->ptr, self->ptr, 1);
    }
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}

/* moves ownership of a resource from one OwnedPtr to another, releasing the destination's old resource */
GAME_FN(0x40f0d0, THISCALL, OwnedPtr *, OwnedPtr_MoveAssign, (OwnedPtr *self, OwnedPtr *other)) {
    if (self != other) {
        void *old_ptr = self->ptr;
        if (old_ptr != other->ptr) {
            if (self->owns != 0 && old_ptr != NULL) {
                CALL_THIS(*(uint32_t *)*(uint32_t *)old_ptr, old_ptr, 1);
            }
            self->owns = other->owns;
            other->owns = 0;
            self->ptr = other->ptr;
            return self;
        }
        self->owns = other->owns;
        other->owns = 0;
    }
    return self;
}

GAME_REF_DESTRUCT(0x411a90, SharedRef_PopScene, SceneRef_Vtable, VCALL(obj, 0x1c, 1))

GAME_REF_DESTRUCT(0x412260, SharedRef_DestructLayer, LayerRef_Vtable, VCALL(obj, 0, 1))

/* SharedRef destructor: leaves the share ring, deleting the object if it was the last holder */
GAME_FN(0x4122e0, THISCALL, void, SharedRef_DestructSceneFactory, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = ADDR(SceneFactoryRef_Vtable);
    if (next) {
        if (next == self) {
            CALL(Mem_Free, self->obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            self->vtbl = ADDR(BaseRef_Vtable);
            return;
        }
        next->prev = self->prev;
        self->prev->next = self->next;
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}

GAME_REF_DESTRUCT(0x412340, SharedRef_DestructScene, SceneRef_Vtable, VCALL(obj, 0x1c, 1))

GAME_REF_RELEASE(0x4123c0, SharedRef_ReleaseScene, VCALL(obj, 0x1c, 1))

typedef struct Obj412 Obj412;

struct Obj412 {
    uint32_t pad_00;      /* 0x00 */
    SharedRef ref04;      /* 0x04 */
    uint32_t pad_14[2];   /* 0x14 */
    SharedRef ref1c;      /* 0x1c */
    uint32_t pad_2c;      /* 0x2c */
    uint8_t pad_30[0x2c]; /* 0x30 */
    uint32_t field_5c;    /* 0x5c */
};
_Static_assert(offsetof(Obj412, ref04) == 4 && offsetof(Obj412, ref1c) == 0x1c && offsetof(Obj412, field_5c) == 0x5c, "Obj412");

/* releases one holder of a shared object; the last holder destroys the owned object and its subobjects */
GAME_FN(0x412410, THISCALL, void, SharedRef_DestructSceneStack, (SharedRef *self))
{
    SharedRef *next = self->next;

    self->vtbl = ADDR(SceneStackRef_Vtable);
    if (next == NULL) {
        self->obj = NULL;
        self->vtbl = ADDR(BaseRef_Vtable);
        return;
    }
    if (next != self) {
        next->prev = self->prev;
        self->prev->next = self->next;
    } else {
        Obj412 *obj = (Obj412 *)self->obj;
        if (obj != NULL) {
            while (obj->field_5c != 0) {
                CALL(Deque_PopFront, &obj->pad_30[0]);
            }
            obj->ref1c.vtbl = ADDR(SceneRef_Vtable);
            CALL(SharedRef_ReleaseScene, &obj->ref1c);
            obj->ref1c.vtbl = ADDR(BaseRef_Vtable);

            next = (SharedRef *)obj->ref04.next;
            obj->ref04.vtbl = ADDR(SceneFactoryRef_Vtable);
            if (next != NULL) {
                if (next == &obj->ref04) {
                    CALL(Mem_Free, obj->ref04.obj);
                } else {
                    next->prev = obj->ref04.prev;
                    obj->ref04.prev->next = obj->ref04.next;
                }
                obj->ref04.prev = NULL;
                obj->ref04.next = NULL;
            }
            obj->ref04.obj = NULL;
            obj->ref04.vtbl = ADDR(BaseRef_Vtable);
            CALL(Mem_Free, obj);
        }
    }
    self->prev = NULL;
    self->next = NULL;
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}

GAME_REF_RELEASE(0x412530, SharedRef_ReleaseSceneStack, CALL(SceneScript_Destruct, obj); CALL(Mem_Free, obj))

/* takes one shared pointer out of a vector: moves the later ones down and destroys the last */
GAME_FN(0x412590, THISCALL, SharedRef *, Vector_EraseGameScreen, (Vector *self, SharedRef *at))
{
    SharedRef *end = (SharedRef *)self->last;

    for (SharedRef *to = at, *from = at + 1; from != end; to++, from++) {
        VCALL(to, 4);
        if (from->next != NULL) {
            to->next = from;
            to->prev = from->prev;
            from->prev->next = to;
            from->prev = to;
        }
        to->obj = from->obj;
    }

    end = (SharedRef *)self->last;
    for (SharedRef *p = end - 1; p != end; p++) {
        VCALL(p, 0, 0);
    }

    self->last -= 0x10;
    return at;
}

GAME_REF_DESTRUCT(0x412630, SharedRef_DestructGameScreen, GameScreenRef_Vtable, VCALL(obj, 0xc, 1))

GAME_REF_RELEASE(0x4126b0, SharedRef_ReleaseGameScreen, VCALL(obj, 0xc, 1))

GAME_DELETE(0x412700, SharedRef_DeleteLayer, SharedRef_DestructLayer)
GAME_DELETE(0x412720, SharedRef_DeleteSceneFactory, SharedRef_DestructSceneFactory)
GAME_DELETE(0x412740, SharedRef_DeleteScene, SharedRef_DestructScene)
GAME_DELETE(0x412760, SharedRef_DeleteSceneStack, SharedRef_DestructSceneStack)
GAME_DELETE(0x412780, SharedRef_DeleteGameScreen, SharedRef_DestructGameScreen)

GAME_REF_DESTRUCT(0x417e40, SharedRef_DestructBustUpPicture, BustUpPictureRef_Vtable, VCALL(obj, 0, 1))

GAME_DELETE(0x417f20, SharedRef_DeleteBustUpPicture, SharedRef_DestructBustUpPicture)

GAME_REF_CONSTRUCT(0x41a700, SharedRef_InitCardPicture, CardPictureRef_Vtable)

GAME_REF_DESTRUCT(0x41a730, SharedRef_DestructCardPicture, CardPictureRef_Vtable, VCALL(obj, 0, 1))

GAME_DELETE(0x41a7b0, SharedRef_DeleteCardPicture, SharedRef_DestructCardPicture)

/* Tears down a shared-reference object: unlinks it from its sharing ring, deleting the
 * object when it was the last one, then points the vtable back at the base destructor */
GAME_FN(0x41cb60, THISCALL, void, SharedRef_DestructMouse, (SharedRef *self)) {
    self->vtbl = ADDR(MouseRef_Vtable);
    if (self->next != NULL) {
        if (self->next == self) {
            if (self->obj != NULL) {
                uint32_t obj_vtbl = *(uint32_t *)self->obj;
                CALL_THIS(*(uint32_t *)(obj_vtbl + 0x24), self->obj, 1);
            }
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}

/* lets go of a shared reference: unlinks it from the ring, deleting the object for the last user */
GAME_FN(0x41cbe0, THISCALL, void, SharedRef_DestructTextStyle, (SharedRef *self)) {
    self->vtbl = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    if (self->next) {
        if (self->next != self) {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        } else if (self->obj) {
            VCALL(self->obj, 0, 1);     /* the deleting destructor */
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}

GAME_REF_CONSTRUCT(0x41cc60, SharedRef_InitTextLayout, SharedRef_TextLayoutVtable)

GAME_REF_DESTRUCT(0x41cc90, SharedRef_DestructTextLayout, SharedRef_TextLayoutVtable, VCALL(obj, 0, 1))

GAME_DELETE(0x41cd10, SharedRef_DeleteMouse, SharedRef_DestructMouse)
GAME_DELETE(0x41cd30, SharedRef_DeleteTextStyle, SharedRef_DestructTextStyle)
GAME_DELETE(0x41cd50, SharedRef_DeleteTextLayout, SharedRef_DestructTextLayout)

/* initializes a list node with a null object and no shared reference */
GAME_FN(0x41def0, THISCALL, uint32_t, SharedRef_InitEmptyCardView, (uint32_t self)) {
    return CALL(SharedRef_InitCardView, self, 0, 0);
}

GAME_REF_CONSTRUCT(0x41e960, SharedRef_InitCardView, CardViewRef_Vtable)

GAME_REF_COPY_NEW(0x41ed00, SharedRef_CopyCardView, CardViewRef_Vtable)

/* shared reference that unlinks itself from the ring of holders; the last one destroys the LanGame */
GAME_FN(0x421eb0, THISCALL, void, SharedRef_DestructLanGame, (SharedRef *self)) {
    self->vtbl = ADDR(LanGameRef_Vtable);
    if (self->next != NULL) {
        if (self->next == self) {
            LanGame *game = (LanGame *)self->obj;
            if (game != NULL) {
                *(uint32_t *)game->text_sprite = (ADDR(TextLayoutRef_BaseVtable) + 0x30);  /* the text sprite's vtable */
                CALL(Font_Destruct, game->text_sprite + 0x80);
                CALL(Surface_Destruct, game->text_sprite);
                char *text = game->name.text;
                if (text != NULL) {
                    uint8_t *users = (uint8_t *)text - 1;
                    uint8_t sharing = *users;
                    if (sharing == 0 || sharing == 0xff) {
                        CALL(Mem_Free, users);
                    } else {
                        *users = sharing - 1;
                    }
                }
                game->name.text = NULL;
                game->name.length = 0;
                game->name.room = 0;
                CALL(Mem_Free, game);
            }
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
        self->obj = NULL;
        self->vtbl = ADDR(BaseRef_Vtable);
        return;
    }
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}

GAME_REF_RELEASE(0x421fb0, SharedRef_ReleaseLanGame, CALL(LanGame_Destruct, obj); CALL(Mem_Free, obj))

GAME_DELETE(0x422010, SharedRef_DeleteLanGame, SharedRef_DestructLanGame)

GAME_REF_CONSTRUCT(0x422140, SharedRef_InitLanGame, LanGameRef_Vtable)

GAME_REF_COPY_TO(0x422370, SharedRef_CopyLanGame, LanGameRef_Vtable)

GAME_EMPTY_INIT(0x4223c0, LanGame_StaticInit)

/* Holds a reference to the default text style. */
GAME_FN(0x43f880, THISCALL, TextLayoutRef *, TextStyle_ConstructHolder, (TextLayoutRef *self))
{
    SharedRef *layout = &self->layout;

    layout->obj = NULL;
    layout->vtbl = ADDR(SharedRef_TextLayoutVtable);
    layout->prev = NULL;
    layout->next = NULL;
    self->vtbl = ADDR(TextLayoutRef_Vtable);

    volatile SharedRef made = {0, NULL, NULL, NULL};
    void *factory = (void *)TextLayout_Factory;
    SharedRef *source = (SharedRef *)VCALL(factory, 0x04, (SharedRef *)&made);

    if (layout != source) {
        VCALL(layout, 0x04);
        if (source->next) {
            layout->next = source;
            layout->prev = source->prev;
            source->prev->next = layout;
            source->prev = layout;
        }
        layout->obj = source->obj;
    }

    made.vtbl = ADDR(SharedRef_TextLayoutVtable);
    SharedRef *next = made.next;
    if (next) {
        if (next == (SharedRef *)&made) {
            void *obj = made.obj;
            if (obj) {
                VCALL(obj, 0x00, 1);
            }
        } else {
            next->prev = made.prev;
            SharedRef *prev = made.prev;
            prev->next = made.next;
        }
    }

    return self;
}

GAME_REF_DESTRUCT(0x442fd0, SharedRef_DestructButton, ButtonRef_Vtable, VCALL(obj, 0, 1))

GAME_REF_RELEASE(0x443050, SharedRef_Release, VCALL(obj, 0, 1))

GAME_DELETE(0x4430a0, SharedRef_DeleteButton, SharedRef_DestructButton)

/* a std::vector of shared references, 16-byte elements (MSVC layout) */
typedef struct RefVec RefVec;

struct RefVec {
    uint32_t unknown0;   /* 0x00 */
    SharedRef *first;    /* 0x04 */
    SharedRef *last;     /* 0x08 */
    SharedRef *capEnd;   /* 0x0c */
};
_Static_assert(offsetof(RefVec, first) == 4
    && offsetof(RefVec, last) == 8
    && offsetof(RefVec, capEnd) == 0xc, "RefVec");

/* copy-assignment of a shared reference, as the compiler inlined it here */
static void SharedRef_AssignInline(SharedRef *dst, SharedRef *src) {
    if (dst == src) return;
    VCALL(dst, 4);
    if (src->next != 0) {
        dst->next = src;
        dst->prev = src->prev;
        src->prev->next = dst;
        src->prev = dst;
    }
    dst->obj = src->obj;
}

/* vector insert of count copies of *val at pos */
GAME_FN(0x4430c0, THISCALL, uint32_t, Vector_InsertButtonRefs,
        (RefVec *self, SharedRef *pos, uint32_t count, SharedRef *val)) {
    uint32_t posAddr = (uint32_t)pos;
    uint32_t valAddr = (uint32_t)val;
    uint32_t lastAddr = (uint32_t)self->last;
    uint32_t freeRoom = (uint32_t)((int32_t)((uint32_t)self->capEnd - lastAddr) >> 4);

    if (freeRoom < count) {
        uint32_t firstAddr = (uint32_t)self->first;
        uint32_t oldCount;
        uint32_t grown;
        if (firstAddr != 0) {
            oldCount = (uint32_t)((int32_t)(lastAddr - firstAddr) >> 4);
            grown = (count < oldCount) ? oldCount : count;
        } else {
            oldCount = 0;
            grown = count;
        }
        uint32_t total = grown + oldCount;
        uint32_t allocCount = total;
        if ((int32_t)allocCount < 0) allocCount = 0;
        uint32_t store = CALL(Mem_Alloc, allocCount << 4);

        uint32_t dest = store;
        uint32_t src = (uint32_t)self->first;
        while (src != posAddr) {
            CALL(SharedRef_CopyButton, dest, src);
            src += 16;
            dest += 16;
        }
        uint32_t left = count;
        while (left != 0) {
            CALL(SharedRef_CopyButton, dest, valAddr);
            dest += 16;
            left--;
        }
        uint32_t tailSrc = posAddr, lastEnd = (uint32_t)self->last;
        while (tailSrc != lastEnd) {
            CALL(SharedRef_CopyButton, dest, tailSrc);
            tailSrc += 16;
            dest += 16;
        }
        uint32_t oldLast = (uint32_t)self->last;
        uint32_t elem = (uint32_t)self->first;
        while (elem != oldLast) {
            SharedRef *ref = (SharedRef *)elem;
            VCALL(ref, 0, 0);
            elem += 16;
        }
        CALL(Mem_Free, self->first);
        firstAddr = (uint32_t)self->first;

        uint32_t newLast;
        self->capEnd = (SharedRef *)(store + (total << 4));
        if (firstAddr == 0) {
            self->first = (SharedRef *)store;
            newLast = store + (count << 4);
            self->last = (SharedRef *)newLast;
            return newLast;
        } else {
            self->first = (SharedRef *)store;
            uint32_t moved = (uint32_t)((int32_t)((uint32_t)self->last - firstAddr) >> 4);
            newLast = store + ((moved + count) << 4);
            self->last = (SharedRef *)newLast;
            return newLast;
        }
    }

    uint32_t tail = (uint32_t)((int32_t)(lastAddr - posAddr) >> 4);
    if (tail >= count) {
        if (count == 0) return freeRoom;
        uint32_t bytes = count << 4;
        uint32_t src = lastAddr - bytes;
        uint32_t dest = lastAddr;
        while (src != lastAddr) {
            CALL(SharedRef_CopyButton, dest, src);
            src += 16;
            dest += 16;
        }
        uint32_t oldLast = (uint32_t)self->last;
        uint32_t moveSrc = oldLast - bytes;
        uint32_t moveDest = oldLast;
        if (posAddr != moveSrc) {
            do {
                moveSrc -= 16;
                moveDest -= 16;
                SharedRef_AssignInline((SharedRef *)moveDest, (SharedRef *)moveSrc);
            } while (moveSrc != posAddr);
        }
        uint32_t fill = posAddr;
        uint32_t fillEnd = posAddr + bytes;
        while (fill != fillEnd) {
            if (fill != valAddr) {
                SharedRef_AssignInline((SharedRef *)fill, val);
            }
            fill += 16;
        }
        uint32_t newLast = (uint32_t)self->last + bytes;
        self->last = (SharedRef *)newLast;
        return newLast;
    } else {
        uint32_t bytes = count << 4;
        if (posAddr != lastAddr) {
            uint32_t src = posAddr;
            uint32_t dest = posAddr + bytes;
            while (src != lastAddr) {
                CALL(SharedRef_CopyButton, dest, src);
                src += 16;
                dest += 16;
            }
        }
        uint32_t oldLast = (uint32_t)self->last;
        uint32_t tailCount = (uint32_t)((int32_t)(oldLast - posAddr) >> 4);
        uint32_t remaining = count - tailCount;
        uint32_t dest = oldLast;
        while (remaining != 0) {
            CALL(SharedRef_CopyButton, dest, valAddr);
            dest += 16;
            remaining--;
        }
        uint32_t fill = posAddr;
        oldLast = (uint32_t)self->last;
        while (fill != oldLast) {
            CALL(SharedRef_Assign, fill, valAddr);
            fill += 16;
        }
        uint32_t newLast = (uint32_t)self->last + bytes;
        self->last = (SharedRef *)newLast;
        return bytes;
    }
}

GAME_REF_COPY_NEW(0x4433a0, SharedRef_CopyButton, ButtonRef_Vtable)

/* lets go of its own object, then shares the other's */
GAME_FN(0x4433f0, THISCALL, SharedRef *, SharedRef_Assign, (SharedRef *self, SharedRef *other)) {
    if (self != other) {
        VCALL(self, 4);
        if (other->next) {
            self->next = other;
            self->prev = other->prev;
            other->prev->next = self;
            other->prev = self;
        }
        self->obj = other->obj;
    }
    return self;
}

/* constructor for a circular-list node: sets vtable and owner; self-links if flag is set, otherwise clears links */
typedef struct ListNode ListNode;

struct ListNode {
    void *vtbl;         /* 0x00 */
    uint32_t owner;     /* 0x04 */
    ListNode *next;     /* 0x08 */
    ListNode *prev;     /* 0x0c */
};
_Static_assert(offsetof(ListNode, owner) == 4 && offsetof(ListNode, next) == 8 && offsetof(ListNode, prev) == 0xc, "ListNode");

GAME_FN(0x448c20, THISCALL, ListNode *, SharedRef_ConstructTextStyle, (ListNode *self, uint32_t owner, uint32_t flag)) {
    self->owner = owner;
    self->vtbl = (void *)(ADDR(TextLayoutRef_BaseVtable) + 0x28);
    if ((uint8_t)flag != 0) {
        self->prev = self;
        self->next = self;
    } else {
        self->prev = NULL;
        self->next = NULL;
    }
    return self;
}

/* builds a temporary shared ref around param, inserts it into the vector, then releases it */
GAME_FN(0x448c50, THISCALL, void, Vector_PushSharedRef, (uint32_t self, void **param)) {
    SharedRef ref;
    ref.obj = NULL;
    ref.vtbl = ADDR(EffectRef_Vtable);
    ref.prev = NULL;
    ref.next = NULL;
    CALL_THIS(EffectRef_Vtable[1], &ref);
    if (param != NULL) {
        ref.obj = param;
        ref.prev = &ref;
        ref.next = &ref;
    }
    CALL(Vector_InsertEffectRefs, self, FIELD(uint32_t, self, 8), 1, &ref);
    ref.vtbl = ADDR(EffectRef_Vtable);
    if (ref.next != NULL) {
        if (ref.next == &ref) {
            if (ref.obj != NULL) {
                CALL_THIS(((uint32_t *)*(void **)ref.obj)[0], ref.obj, 1);
                return;
            }
        } else {
            ref.next->prev = ref.prev;
            ref.prev->next = ref.next;
        }
    }
}

/* releases a shared reference and resets the object to its base vtable */
GAME_FN(0x448d30, THISCALL, void, SharedRef_DestructInput, (SharedRef *self)) {
    self->vtbl = ADDR(InputRef_Vtable);
    if (self->next != NULL) {
        if (self->next == self) {
            if (self->obj != NULL) {
                CALL_THIS(((uint32_t *)*(uint32_t *)self->obj)[0x24 / 4], self->obj, 1);
            }
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}

/* shared-ref release: the last holder runs the object's deleting destructor */
GAME_FN(0x448db0, THISCALL, void, SharedRef_Unlink, (SharedRef *self)) {
    if (self->next != NULL) {
        if (self->next == self) {
            if (self->obj != NULL) {
                CALL_THIS(((uint32_t *)*(uint32_t *)self->obj)[0x24 / 4], self->obj, 1);
                self->prev = NULL;
                self->next = NULL;
                self->obj = NULL;
                return;
            }
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
}

GAME_REF_CONSTRUCT(0x448e00, SharedRef_ConstructPanel, PanelRef_Vtable)

GAME_REF_CONSTRUCT(0x448e30, SharedRef_ConstructQuestionWindow, QuestionWindowRef_Vtable)

GAME_REF_DESTRUCT(0x448e60, SharedRef_DestructQuestionWindow, QuestionWindowRef_Vtable, VCALL(obj, 0, 1))

GAME_REF_CONSTRUCT(0x448ee0, SharedRef_ConstructNoticeWindow, NoticeWindowRef_Vtable)

GAME_REF_DESTRUCT(0x448f10, SharedRef_DestructNoticeWindow, NoticeWindowRef_Vtable, VCALL(obj, 0, 1))

GAME_DELETE(0x448f90, SharedRef_DeleteInput, SharedRef_DestructInput)
GAME_DELETE(0x448fb0, SharedRef_DeletePanel, SharedRef_DestructPanel)

GAME_REF_DESTRUCT(0x448fd0, SharedRef_DestructPanel, PanelRef_Vtable, VCALL(obj, 0, 1))

GAME_DELETE(0x449050, SharedRef_DeleteShuffleScreen, SharedRef_DestructQuestionWindow)
GAME_DELETE(0x449070, SharedRef_DeleteCardGrid, SharedRef_DestructNoticeWindow)
GAME_EMPTY_INIT(0x449090, Button_StaticInit)

GAME_REF_RELEASE(0x44b1d0, SharedRef_ReleaseReplayEvent, CALL(Mem_Free, obj))

GAME_DELETE(0x44b220, SharedRef_DeleteReplayEvent, SharedRef_DestructReplayEvent)

GAME_REF_DESTRUCT(0x44b240, SharedRef_DestructReplayEvent, ReplayEventRef_Vtable, CALL(Mem_Free, obj))

GAME_REF_COPY_TO(0x44b640, SharedRef_CopyReplayEvent, ReplayEventRef_Vtable)

GAME_REF_DESTRUCT(0x44e090, SharedRef_DestructPopup, PopupRef_Vtable, VCALL(obj, 0, 1))

GAME_DELETE(0x44e110, SharedRef_DeletePopup, SharedRef_DestructPopup)
GAME_DELETE(0x44e130, SharedRef_DeleteTutorial, SharedRef_DestructTutorial)

GAME_REF_DESTRUCT(0x44e150, SharedRef_DestructTutorial, TutorialRef_Vtable, VCALL(obj, 0, 1))

/* destroys the vector of strings: every element, then the array and its allocator block */
static void DestroyStringVector(void *obj) {
    Vector *vec = (Vector *)obj;
    uint8_t *last = vec->last;
    for (uint8_t *element = vec->first; element != last; element += sizeof(String))
        CALL(String_Tidy, (String *)element, 1);
    CALL(Mem_Free, vec->first);
    vec->first = NULL;
    vec->last = NULL;
    vec->end = NULL;
    CALL(Mem_Free, vec);
}

/* shared-ref destructor: the last holder destroys a vector of strings */
GAME_FN(0x45b760, THISCALL, void, SharedRef_DestructStringList, (SharedRef *self)) {
    self->vtbl = ADDR(StringListRef_Vtable);
    SHARED_REF_LEAVE(self, DestroyStringVector(obj))
    self->vtbl = ADDR(BaseRef_Vtable);
}

/* shared-reference release: last holder tears down a refcounted-element vector and frees it */
GAME_FN(0x45b830, THISCALL, void, SharedRef_ReleaseStringList, (SharedRef *self)) {
    SharedRef *next = self->next;
    if (next == NULL) {
        self->obj = NULL;
        return;
    }
    if (next == self) {
        Vector *vec = self->obj;
        if (vec != NULL) {
            String *s = (String *)vec->first;
            String *end = (String *)vec->last;
            while (s != end) {
                if (s->text != NULL) {
                    uint8_t *users = (uint8_t *)CALL_THIS(AT_String_UsersByte, s, s->text);
                    if (*users == 0) {
                        CALL_THIS(AT_String_FreeBuffer, s, s->text - 1, s->room + 2);
                    } else {
                        users = (uint8_t *)CALL_THIS(AT_String_UsersByte, s, s->text);
                        if (*users == 0xff) {
                            CALL_THIS(AT_String_FreeBuffer, s, s->text - 1, s->room + 2);
                        } else {
                            users = (uint8_t *)CALL_THIS(AT_String_UsersByte, s, s->text);
                            --*users;
                        }
                    }
                }
                String_Reset(s);
                s++;
            }
            CALL(Mem_Free, vec->first);
            vec->first = NULL;
            vec->last = NULL;
            vec->end = NULL;
            CALL(Mem_Free, vec);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            return;
        }
    } else {
        self->next->prev = self->prev;
        self->prev->next = self->next;
    }
    self->prev = NULL;
    self->next = NULL;
    self->obj = NULL;
}

GAME_REF_DESTRUCT(0x45b910, SharedRef_DestructTextObject, TextObjectRef_Vtable, VCALL(obj, 0, 1))

GAME_DELETE(0x45ba20, SharedRef_DeleteStringList, SharedRef_DestructStringList)
GAME_DELETE(0x45ba40, SharedRef_DeleteTextObject, SharedRef_DestructTextObject)
GAME_DELETE(0x45ba60, SharedRef_DeleteTextPicture, SharedRef_DestructTextPicture)

/* Lets go of the shared text picture reference: the last holder deletes the object, otherwise it leaves the ring. */
GAME_FN(0x45ba80, THISCALL, uint32_t, SharedRef_DestructTextPicture, (SharedRef *self)) {
    uint32_t result;

    self->vtbl = ADDR(TextPictureRef_Vtable);
    result = (uint32_t)self->next;

    if (self->next != NULL) {
        if (self->next == self) {
            void *obj = self->obj;

            if (obj != NULL) {
                result = VCALL(obj, 4, 1);
            } else {
                result = (uint32_t)self;
            }
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
            result = (uint32_t)self->next;
        }

        self->prev = NULL;
        self->next = NULL;
    }

    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
    return result;
}

GAME_FN(0x45cd50, THISCALL, void, SharedRef_ReleaseBytes, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = ADDR(SharedBytes_Vtable);
    if (next != NULL) {
        if (next == self) {
            CALL(Mem_Free, self->obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            self->vtbl = ADDR(BaseRef_Vtable);
            return;
        }
        next->prev = self->prev;
        self->prev->next = self->next;
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}

GAME_DELETE(0x45cdb0, SharedRef_DeleteBytes, SharedRef_ReleaseBytes)

GAME_REF_CONSTRUCT(0x477730, SharedRef_ConstructMouse, MouseRef_Vtable)

/* initializes a shared badge reference; self-links it when the flag is non-zero */
GAME_FN(0x477760, THISCALL, void, SharedRef_ConstructBadge, (SharedRef *self, uint32_t value, uint8_t selfLink)) {
    self->obj = (void *)value;
    self->vtbl = ADDR(BadgeRef_Vtable);
    if (selfLink != 0) {
        self->next = self;
        self->prev = self;
    } else {
        self->next = NULL;
        self->prev = NULL;
    }
}

/* releases a shared reference and resets both vtables of the object */
typedef struct SharedRefV SharedRefV;

struct SharedRefV {
    void **vtbl;        /* 0x00 */
    void **obj;         /* 0x04  object, whose vtable[0] is the deleting destructor */
    SharedRefV *next;   /* 0x08  NULL when not sharing */
    SharedRefV *prev;   /* 0x0c */
};
_Static_assert(offsetof(SharedRefV, obj) == 4 && offsetof(SharedRefV, next) == 8 && offsetof(SharedRefV, prev) == 0xc, "SharedRefV");

GAME_FN(0x477790, THISCALL, void, SharedRef_DestructBadge, (SharedRefV *self)) {
    self->vtbl = (void **)ADDR(BadgeRef_Vtable);
    if (self->next) {
        if (self->next == self) {
            if (self->obj) {
                CALL_THIS(((uint32_t *)*self->obj)[0], self->obj, 1);
            }
        } else {
            /* aligned(1): prev is re-read even if the first store clips it */
            typedef uint32_t __attribute__((may_alias, aligned(1))) link_t;
            FIELD(link_t, self->next, 0xc) = FIELD(link_t, self, 0xc);
            FIELD(link_t, FIELD(link_t, self, 0xc), 0x8) = FIELD(link_t, self, 0x8);
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = (void **)ADDR(BaseRef_Vtable);
}

/* shared-ref destructor: unlinks from the ring, releases the object if it was the only reference */
GAME_FN(0x4778e0, THISCALL, void, SharedRef_DestructNumber, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = (uint32_t)ADDR(NumberRef_Vtable);
    if (next != NULL) {
        if (self == next) {
            CALL(Mem_Free, self->obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            self->vtbl = (uint32_t)ADDR(BaseRef_Vtable);
            return;
        }
        next->prev = self->prev;
        self->prev->next = self->next;
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = (uint32_t)ADDR(BaseRef_Vtable);
}

GAME_REF_CONSTRUCT(0x4779d0, SharedRef_ConstructTile, TileRef_Vtable)

GAME_REF_DESTRUCT(0x477a00, SharedRef_DestructTile, TileRef_Vtable, VCALL(obj, 0, 1))

/* destructor for a shared-reference object on a circular list; sets vtable, unlinks, frees obj if last */
GAME_FN(0x477a80, THISCALL, void, SharedRef_DestructArray, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = ADDR(ArrayRef_Vtable);
    if (next) {
        if (next == self) {
            CALL(Mem_Free, self->obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            self->vtbl = ADDR(BaseRef_Vtable);
            return;
        }
        next->prev = self->prev;
        self->prev->next = self->next;
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}

GAME_REF_DESTRUCT(0x477ae0, SharedRef_DestructSideBalance, SideBalanceRef_Vtable, VCALL(obj, 0, 1))

GAME_REF_CONSTRUCT(0x477b60, SharedRef_ConstructString, StringRef_Vtable)

/* tears down a shared reference: the sole owner frees its string, peers just leave the ring */
GAME_FN(0x477b90, THISCALL, void, SharedRef_DestructString, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = ADDR(StringRef_Vtable);

    if (next != NULL) {
        if (next == self) {
            String *s = (String *)self->obj;
            if (s != NULL) {
                char *text = s->text;
                if (text != NULL) {
                    uint8_t *users = (uint8_t *)text - 1;
                    uint8_t count = *users;
                    if (count == 0 || count == 0xff) {
                        CALL(Mem_Free, users);
                    } else {
                        *users = (uint8_t)(count - 1);
                    }
                }
                String_Reset(s);
                CALL(Mem_Free, s);
            }
        } else {
            SharedRef *prev = self->prev;
            next->prev = prev;
            prev->next = self->next;
        }

        self->prev = NULL;
        self->next = NULL;
        self->obj = NULL;
        self->vtbl = ADDR(BaseRef_Vtable);
        return;
    }

    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}

GAME_FN(0x477c20, THISCALL, uint32_t, SharedRef_GetObject, (SharedRef *self)) {
    return (uint32_t)self->obj;
}

/* releases a reference to a shared object; last owner of a self-referencing wrapper deletes it */
GAME_FN(0x477c30, THISCALL, void, SharedRef_ReleaseString, (SharedRef *self)) {
    SharedRef *next = self->next;
    if (next == NULL) {
        self->obj = NULL;
        return;
    }
    if (next == self) {
        uint8_t *obj = self->obj;
        if (obj != NULL) {
            uint32_t text = FIELD(uint32_t, obj, 4);
            if (text != 0) {
                uint8_t *users = (uint8_t *)(text - 1);
                uint8_t uses = *users;
                if (uses == 0 || uses == 0xff) {
                    CALL(Mem_Free, users);
                } else {
                    *users = (uint8_t)(uses - 1);
                }
            }
            FIELD(uint32_t, obj, 4) = 0;
            FIELD(uint32_t, obj, 8) = 0;
            FIELD(uint32_t, obj, 0xc) = 0;
            CALL(Mem_Free, obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            return;
        }
    } else {
        next->prev = self->prev;
        self->prev->next = self->next;
    }
    self->prev = NULL;
    self->next = NULL;
    self->obj = NULL;
}

GAME_DELETE(0x477d30, SharedRef_DeleteBadge, SharedRef_DestructBadge)
GAME_DELETE(0x477d50, SharedRef_DeleteNumber, SharedRef_DestructNumber)
GAME_DELETE(0x477d70, SharedRef_DeleteTile, SharedRef_DestructTile)
GAME_DELETE(0x477d90, SharedRef_DeleteArray, SharedRef_DestructArray)
GAME_DELETE(0x477db0, SharedRef_DeleteSideBalance, SharedRef_DestructSideBalance)
GAME_DELETE(0x477dd0, SharedRef_DeleteString, SharedRef_DestructString)

GAME_REF_COPY_NEW(0x479450, SharedRef_CopyTile, TileRef_Vtable)

GAME_REF_COPY_NEW(0x479500, SharedRef_CopyArray, ArrayRef_Vtable)

GAME_REF_COPY_NEW(0x479550, SharedRef_CopyBadge, BadgeRef_Vtable)

GAME_REF_COPY_NEW(0x4795a0, SharedRef_CopyNumber, NumberRef_Vtable)

/* copies a shared reference to the same object and links it into the ring headed by `ring`
 * (left unlinked when the ring's next is NULL) */
GAME_FN(0x4795f0, CDECLCALL, uint32_t, SharedRef_CopyString, (SharedRef *ref, SharedRef *ring)) {
    if (ref == NULL)
        return 0;

    ref->vtbl = ADDR(StringRef_Vtable);
    if (ring->next != NULL) {
        ref->next = ring;
        ref->prev = ring->prev;
        ring->prev->next = ref;
        ring->prev = ref;
    } else {
        ref->next = NULL;
        ref->prev = NULL;
    }
    ref->obj = ring->obj;
    return (uint32_t)ref;
}

GAME_REF_COPY_TO(0x479640, SharedRef_CopyPanel, PanelRef_Vtable)

GAME_REF_CONSTRUCT(0x480180, SharedRef_ConstructLayer, LayerRef_Vtable)

/* destructor of a registry-key shared reference: leaves the ring and frees the shared string it holds */
GAME_FN(0x482c20, THISCALL, void, SharedRef_DestructKey, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = ADDR(RegKeyRef_Vtable);
    if (next == NULL) {
        self->obj = NULL;
        self->vtbl = ADDR(BaseRef_Vtable);
        return;
    }
    if (next == self) {
        uint32_t *holder = (uint32_t *)self->obj;
        if (holder != NULL) {
            uint32_t text = holder[2];
            if (text != 0) {
                uint8_t *users = (uint8_t *)(text - 1);
                uint8_t count = *users;
                /* the user count sits in the byte in front of the text */
                if (count == 0 || count == 0xff) {
                    CALL(Mem_Free, users);
                } else {
                    *users = (uint8_t)(count - 1);
                }
            }
            holder[2] = 0;
            holder[3] = 0;
            holder[4] = 0;
            CALL(Mem_Free, holder);
        }
    } else {
        next->prev = self->prev;
        self->prev->next = self->next;
    }
    self->prev = NULL;
    self->next = NULL;
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}

GAME_REF_RELEASE(0x482cb0, SharedRef_ReleaseKey, CALL(NamedEntry_Destruct, obj); CALL(Mem_Free, obj))

GAME_REF_COPY_NEW(0x4830d0, SharedRef_CopyKey, RegKeyRef_Vtable)

GAME_REF_CONSTRUCT(0x486020, SharedRef_ConstructInput, InputRef_Vtable)

GAME_REF_CONSTRUCT(0x486070, SharedRef_ConstructFileWindow, FileWindowRef_Vtable)

GAME_REF_DESTRUCT(0x4860a0, SharedRef_DestructFileWindow, FileWindowRef_Vtable, VCALL(obj, 0, 1))

GAME_REF_CONSTRUCT(0x486120, SharedRef_ConstructMessageBox, MessageBoxRef_Vtable)

GAME_REF_DESTRUCT(0x486150, SharedRef_DestructMessageBox, MessageBoxRef_Vtable, VCALL(obj, 0, 1))

GAME_DELETE(0x486220, SharedRef_DeleteFileWindow, SharedRef_DestructFileWindow)
GAME_DELETE(0x486240, SharedRef_DeleteMessageBox, SharedRef_DestructMessageBox)

GAME_REF_DESTRUCT(0x48ed30, SharedRef_DestructModule, ModuleRef_Vtable, VCALL(obj, 0, 1))

GAME_DELETE(0x48edb0, SharedRef_DeleteModule, SharedRef_DestructModule)

GAME_REF_COPY_TO(0x48fa80, SharedRef_CopyModule, ModuleRef_Vtable)

GAME_EMPTY_INIT(0x48fad0, SharedRef_StaticInitModule)

GAME_REF_DESTRUCT(0x490950, SharedRef_DestructAudioFactory, AudioFactoryRef_Vtable, VCALL(obj, 0, 1))

GAME_DELETE(0x4909d0, SharedRef_DeleteAudioFactory, SharedRef_DestructAudioFactory)
GAME_EMPTY_INIT(0x4909f0, SharedRef_StaticInitAudioFactory)

GAME_REF_DESTRUCT(0x495190, SharedRef_DestructMusicData, MusicDataRef_Vtable, VCALL(obj, 0, 1))

GAME_DELETE(0x495260, SharedRef_DeleteMusicData, SharedRef_DestructMusicData)

/* lets go of the shared object this node holds and leaves the ring of references */
GAME_FN(0x4a7b20, THISCALL, void, SharedRef_DestructRect, (SharedRef *self)) {
    self->vtbl = ADDR(RectRef_Vtable);
    if (self->next) {
        if (self->next == self) {
            CALL(Mem_Free, self->obj);
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}

GAME_DELETE(0x4a7b80, SharedRef_DeleteRect, SharedRef_DestructRect)

GAME_REF_COPY_NEW(0x4a8240, SharedRef_ConstructCopy, RectRef_Vtable)

GAME_REF_CONSTRUCT(0x543d90, SharedRef_InitStringList, StringListRef_Vtable)

/* destructor of a shared Archive ref: unlinks from the ring, destroys and frees the archive when it was the last owner */
GAME_FN(0x543df0, THISCALL, void, SharedRef_DestructArchive, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = ADDR(ArchiveRef_Vtable);
    if (next == NULL) {
        self->obj = NULL;
        self->vtbl = ADDR(BaseRef_Vtable);
        return;
    }
    if (next == self) {
        Archive *archive = (Archive *)self->obj;
        if (archive != NULL) {
            void *data;
            archive->entries.vtbl = ADDR(OwnedArray_ArchiveEntryVtable);
            data = archive->entries.data;
            if (data != NULL && archive->entries.owns != 0) {
                CALL(Mem_Free, data);
                archive->entries.owns = 0;
            }
            archive->entries.data = NULL;
            {
                uint8_t *text = (uint8_t *)archive->path.text;
                if (text != NULL) {
                    uint8_t users = text[-1];
                    if (users == 0 || users == 0xff) {
                        CALL(Mem_Free, text - 1);
                    } else {
                        text[-1] = (uint8_t)(users - 1);
                    }
                }
            }
            archive->path.text = NULL;
            archive->path.length = 0;
            archive->path.room = 0;
            CALL(Mem_Free, archive);
        }
    } else {
        next->prev = self->prev;
        self->prev->next = self->next;
    }
    self->prev = NULL;
    self->next = NULL;
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}

GAME_REF_RELEASE(0x543ea0, SharedRef_ReleaseArchive, CALL(Archive_Destruct, obj); CALL(Mem_Free, obj))

/* One link in the ring of references to a shared buffer */
typedef struct RingNode {
    uint32_t vtbl;          /* 0x00 */
    void *data;             /* 0x04  the buffer itself */
    uint32_t field_08;      /* 0x08 */
    uint32_t field_0c;      /* 0x0c */
    struct RingNode *next;  /* 0x10 */
    struct RingNode *prev;  /* 0x14 */
} RingNode;
_Static_assert(offsetof(RingNode, data) == 0x04 &&
               offsetof(RingNode, field_0c) == 0x0c &&
               offsetof(RingNode, next) == 0x10 &&
               offsetof(RingNode, prev) == 0x14, "RingNode");

/* Detaches the node from its ring of shared references, frees its buffer and resets it to a plain PacketBase */
GAME_FN(0x543f70, THISCALL, void, SharedBuffer_Destruct, (RingNode *self)) {
    RingNode *next = self->next;

    self->vtbl = ADDR(SharedBuffer_Vtable);
    if (next != 0) {
        if (next == self) {
            CALL(Mem_Free, self->data);
        } else {
            RingNode *prev = self->prev;
            next->prev = prev;
            /* self->next is read again because the store above may land on it */
            prev->next = self->next;
        }
        self->prev = 0;
        self->next = 0;
    }
    self->data = 0;
    self->field_0c = 0;
    self->vtbl = ADDR(PacketBase_Vtable);
}

GAME_DELETE(0x544090, SharedRef_DeleteArchive, SharedRef_DestructArchive)
GAME_DELETE(0x5440b0, SharedBuffer_Delete, SharedBuffer_Destruct)

/* releases current reference and takes ownership of a new object if non-null */
GAME_FN(0x544120, THISCALL, void, SharedRef_Set, (SharedRef *self, void *obj)) {
    CALL_THIS(FIELD(uint32_t, self->vtbl, 4), self);
    if (obj) {
        self->obj = obj;
        self->prev = self;
        self->next = self;
    }
}

/* releases a shared-ref style handle on a circular list; the last holder frees the object via Mem_Free */
typedef struct SharedHandle SharedHandle;

struct SharedHandle {
    uint32_t pad0;          /* 0x00 */
    void *obj;              /* 0x04 */
    uint32_t pad8;          /* 0x08 */
    uint32_t field_c;       /* 0x0c */
    SharedHandle *next;     /* 0x10 */
    SharedHandle *prev;     /* 0x14 */
};
_Static_assert(offsetof(SharedHandle, obj) == 4, "SharedHandle.obj");
_Static_assert(offsetof(SharedHandle, field_c) == 0xc, "SharedHandle.field_c");
_Static_assert(offsetof(SharedHandle, next) == 0x10, "SharedHandle.next");
_Static_assert(offsetof(SharedHandle, prev) == 0x14, "SharedHandle.prev");

GAME_FN(0x544140, THISCALL, void, SharedBuffer_Release, (SharedHandle *self)) {
    if (self->next) {
        if (self->next == self) {
            CALL(Mem_Free, self->obj);
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->field_c = 0;
}

/* fills count consecutive RefNodes with copies of src */
typedef struct RefNode {
    uint8_t opaque[0x10];
} RefNode;
_Static_assert(sizeof(RefNode) == 0x10, "RefNode");

GAME_FN(0x544380, STDCALL, void, SharedRef_ConstructArchives, (RefNode *self, uint32_t count, RefNode *src))
{
    for (uint32_t i = 0; i < count; i++)
        CALL(SharedRef_CopyArchive, self + i, src);
}

/* for each node in [first,last) other than ref: call its vtable[1], link it into ref's ring before ref if
 * ref is linked, and copy ref's object */
GAME_FN(0x5444c0, CDECLCALL, void, SharedRef_FillRange, (SharedRef *first, SharedRef *last, SharedRef *ref)) {
    for (; first != last; first++) {
        if (first == ref)
            continue;

        VCALL(first, 0x4);
        if (ref->next != NULL) {
            first->next = ref;
            first->prev = ref->prev;
            ref->prev->next = first;
            ref->prev = first;
        }
        first->obj = ref->obj;
    }
}

GAME_REF_COPY_TO(0x544510, SharedRef_CopyArchive, ArchiveRef_Vtable)

GAME_REF_CONSTRUCT(0x55cd10, SceneRef_Construct, SceneRef_Vtable)

/* Copies a scene entry, making the copy share the source's scene object by joining its ring of users */
GAME_FN(0x55d310, CDECLCALL, uint32_t, SceneEntry_Copy, (SceneEntry *out, SceneEntry *source))
{
    if (out != 0) {
        out->scene.vtbl = ADDR(SceneRef_Vtable);
        if (source->scene.next != NULL) {
            out->scene.next = (SharedRef *)source;
            out->scene.prev = source->scene.prev;
            source->scene.prev->next = (SharedRef *)out;
            source->scene.prev = (SharedRef *)out;
        } else {
            out->scene.next = NULL;
            out->scene.prev = NULL;
        }
        out->scene.obj = source->scene.obj;
        out->id = source->id;
    }
    return (uint32_t)out;
}

/* copy constructor of a screen entry: the new reference joins the owner's ring of ones sharing the object */
GAME_FN(0x55d360, THISCALL, void, SceneEntry_CopyConstruct, (SceneEntry *self, SceneEntry *owner)) {
    self->scene.vtbl = ADDR(SceneRef_Vtable);
    if (owner->scene.next != NULL) {
        self->scene.next = &owner->scene;
        self->scene.prev = owner->scene.prev;
        owner->scene.prev->next = &self->scene;
        owner->scene.prev = &self->scene;
    } else {
        self->scene.next = NULL;
        self->scene.prev = NULL;
    }
    self->scene.obj = owner->scene.obj;
    self->id = owner->id;
}

GAME_DELETE(0x55d3b0, SceneRef_Delete, SharedRef_PopScene)

GAME_REF_COPY(0x55d3d0, SceneRef_Copy, SceneRef_Vtable)
