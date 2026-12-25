/* A set of images loaded by name */
#include "../types/image_list.h"
#include "../types/surface.h"

/* assigns a by-value shared ref argument into the ref at this+0x4c and drops the argument */
GAME_FN(0x40dc70, THISCALL, void, ImageList_SetRef, (ImageList *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    SharedRef *src = STACK_ARGS(SharedRef, 0);   /* the by-value argument */
    SharedRef *ref = &self->ref;
    SharedRef *next;
    uint32_t *obj;

    if (ref != src) {
        CALL_THIS(*(uint32_t *)(ref->vtbl + 4), ref);   /* let go of the object ref holds */
        next = src->next;
        if (next != NULL) {
            ref->next = src;
            SharedRef *prev = src->prev;
            ref->prev = prev;
            prev->next = ref;
            next = src->next;   /* re-read: linking into the ring changed src->next */
            src->prev = ref;
        }
        obj = src->obj;
        ref->obj = obj;
    } else {
        obj = src->obj;
        next = src->next;
    }
    src->vtbl = ADDR(ImageRef_Vtable);

    if (next == NULL)
        return;
    if (next == src) {
        if (obj != NULL)
            CALL_THIS(*(uint32_t *)(*obj + 4), obj, 1);
    } else {
        SharedRef *prev = src->prev;
        next->prev = prev;
        prev->next = src->next;   /* re-read: the store above may alias it */
    }
}

/* links a node onto the circular list whose sentinel lives at this+0x4c, sharing the sentinel's object */
GAME_FN(0x40dd30, THISCALL, uint32_t, ImageList_GetRef, (ImageList *self, SharedRef *node)) {
    SharedRef *head = &self->ref;
    node->vtbl = ADDR(ImageRef_Vtable);
    if (head->next != NULL) {
        node->next = head;
        node->prev = head->prev;
        head->prev->next = node;
        head->prev = node;
        node->obj = head->obj;
    } else {
        node->next = NULL;
        node->prev = NULL;
        node->obj = head->obj;
    }
    return (uint32_t)node;
}

/* stores a byte at offset 0x48 of the object */
GAME_FN(0x40dd80, THISCALL, void, ImageList_SetFlag, (ImageList *self, uint8_t value)) {
    self->flag = value;
}

/* remembers the load options used for pictures loaded afterwards */
GAME_FN(0x40eaf0, THISCALL, void, ImageList_SetLoadOptions, (ImageList *self, uint32_t first, uint32_t second, uint32_t third)) {
    self->load_option_a = first;
    self->has_load_options = 1;
    self->load_option_b = second;
    self->load_option_c = third;
}

/* destroys every picture the list owns, then the base asset list */
GAME_FN(0x40eb30, THISCALL, uint32_t, ImageList_Destruct, (ImageList *self)) {
    uint8_t *first, *last, *entry;
    self->vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self, 0x7fffffff);
    first = self->images.first;
    last = self->images.last;
    for (entry = first; entry != last; entry += 8) {
        CALL(OwnedPtr_Destruct, entry);
    }
    self->images.last = first;
    for (entry = self->images.first; entry != first; entry += 8) {
        CALL(OwnedPtr_Destruct, entry);
    }
    CALL(Mem_Free, self->images.first);
    self->images.first = 0;
    self->images.last = 0;
    self->images.end = 0;
    return CALL(AssetList_Destruct, self);
}

/* Loads the picture of one slot: makes a Surface, has it load the slot's file name, and applies the load options. */
GAME_FN(0x40ec00, THISCALL, uint32_t, ImageList_Load, (ImageList *self, uint32_t index)) {
    Vector *images = &self->images;
    OwnedPtr *slot = (OwnedPtr *)images->first + index;

    /* the original frame's own slot for the new pointer, which String_Construct also receives */
    uint32_t *new_ptr_slot = (uint32_t *)((uint8_t *)guest_frame() + 0x20);

    if (slot->owns != 0) {
        Surface *old_surface = (Surface *)CALL(OwnedPtr_Detach, slot);
        if (old_surface != NULL)
            VCALL(old_surface, SURFACE_DELETE, 1u);
    } else {
        slot->owns = 0;
        slot->ptr = NULL;
    }

    Surface *surface = (Surface *)CALL(Mem_Alloc, sizeof(Surface));
    *new_ptr_slot = (uint32_t)surface;
    if (surface != NULL)
        surface = (Surface *)CALL(Surface_Construct, surface);
    slot->ptr = surface;
    slot->owns = 1;

    const char *file_name_text = (const char *)FIELD(char *, (uint8_t *)self->names + index * 8, 0);

    /* the file name as a std::string, which the original kept in its own frame */
    uint32_t file_name[4];
    file_name[0] = ORIG_STACK(uint32_t, -0x14);
    file_name[1] = ORIG_STACK(uint32_t, -0x10);
    file_name[2] = ORIG_STACK(uint32_t, -0x0c);
    file_name[3] = ORIG_STACK(uint32_t, -0x08);

    CALL(String_Construct, (uint8_t *)file_name, file_name_text, (uint8_t *)new_ptr_slot);

    uint32_t ref = CALL(ImageList_GetSlot, (uint8_t *)images, index);
    Surface *loaded = (Surface *)CALL(SharedRef_GetObject, (SharedRef *)ref);
    uint32_t result = VCALL(loaded, SURFACE_LOAD_AND_REMEMBER,
                            file_name[0], file_name[1], file_name[2], file_name[3], 1u);

    if (self->has_load_options != 0) {
        Surface *fresh = (Surface *)((OwnedPtr *)self->images.first + index)->ptr;
        VCALL(fresh, SURFACE_SET_KEY_BYTES,
              self->load_option_a, self->load_option_b, self->load_option_c);
    }

    return result;
}

/* Clears an 8-byte entry and invokes the virtual deleting destructor of its object if present */
GAME_FN(0x40ED00, THISCALL, uint32_t, ImageList_Free, (ImageList *self, uint32_t index))
{
    OwnedPtr *entry = (OwnedPtr *)self->images.first + index;
    uint8_t present = entry->owns;

    entry->owns = 0;

    if (present == 0) {
        entry->ptr = NULL;
        return 0;
    }

    void *object = entry->ptr;
    entry->ptr = NULL;

    if (object != NULL)
        VCALL(object, 0, 1);

    return 0;
}

/* Grows or shrinks the vector of pictures in self->images to self->count, destroying the objects that fall off */
GAME_FN(0x40ed40, THISCALL, void, ImageList_Resize, (ImageList *self)) {
    OwnedPtr tmp;
    tmp.owns = 0;
    tmp.ptr = NULL;

    uint32_t count = self->count;
    uint8_t *begin = (uint8_t *)self->images.first;
    uint32_t size = begin == NULL ? 0 : (uint32_t)((int32_t)((uint8_t *)self->images.last - begin) >> 3);

    if (size < count) {
        CALL(Vector_InsertOwnedPtr, &self->images, self->images.last, count - size, (char *)&tmp);
    } else if (begin != NULL) {
        OwnedPtr *last = (OwnedPtr *)self->images.last;
        if (count < (uint32_t)((int32_t)((uint8_t *)last - begin) >> 3)) {
            OwnedPtr *new_last = (OwnedPtr *)(begin + count * 8);
            for (OwnedPtr *entry = new_last; entry != last; entry++) {
                if (entry->owns != 0 && entry->ptr != NULL)
                    VCALL(entry->ptr, 0, 1);
            }
            self->images.last = (uint8_t *)new_last;
        }
    }

    if (tmp.owns != 0 && tmp.ptr != NULL)
        VCALL(tmp.ptr, 0, 1);
}

/* Destroys every picture in the list and empties it; the vtable call first, so a derived class can react */
GAME_FN(0x40ee40, THISCALL, void, ImageList_FreeAll, (ImageList *self)) {
    VCALL(self, 0x14, 0x7fffffff);
    uint8_t *begin = (uint8_t *)self->images.first;
    OwnedPtr *entry = (OwnedPtr *)begin;
    OwnedPtr *end = (OwnedPtr *)self->images.last;

    for (; entry != end; entry++) {
        if (entry->owns != 0 && entry->ptr != NULL)
            VCALL(entry->ptr, 0, 1);
    }

    self->images.last = begin;
}

GAME_DELETE(0x40f000, ImageList_Delete, ImageList_Destruct)

/* scalar deleting destructor of the base class: runs the destructor, frees the object when the low flag bit is set */
GAME_FN(0x40f030, THISCALL, uint32_t, ImageList_DeleteBase, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x40f020, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}

/* returns a pointer to the 8-byte element at index of an array whose base is stored at self+4 */
GAME_FN(0x40f050, THISCALL, uint32_t, ImageList_GetSlot, (uint8_t *self, int32_t index)) {
    return FIELD(uint32_t, self, 4) + index * 8;
}
