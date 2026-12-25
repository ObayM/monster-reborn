/* Arrays that own their memory */
#include "../types/asset_list.h"

/* drops an OwnedArray's data, keeping it if the array doesn't own its memory */
GAME_FN(0x543dc0, THISCALL, uint32_t, OwnedArray_DestructArchiveEntries, (OwnedArray *self)) {
    uint32_t data = (uint32_t)self->data;
    self->vtbl = ADDR(OwnedArray_ArchiveEntryVtable);
    if (data != 0 && self->owns != 0) {
        data = CALL_THIS(AT_Mem_Free, self, data);
        self->owns = 0;
    }
    self->data = NULL;
    return data;
}

/* releases the optional owned pointer and optionally deletes the object itself */
GAME_FN(0x544040, THISCALL, void *, OwnedArray_DeleteArchiveEntries, (OwnedArray *self, uint32_t flags)) {
    void *data = self->data;
    self->vtbl = ADDR(OwnedArray_ArchiveEntryVtable);
    if (data != NULL && self->owns != 0) {
        CALL(Mem_Free, data);
        self->owns = 0;
    }
    self->data = NULL;
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}

/* move-assign for an owning pointer with an ownership flag: frees current if owned, takes src's pointer and flag, clears src's flag */
typedef struct OwnPtr {
    void *vtbl;     /* 0x00 */
    void *ptr;      /* 0x04 */
    uint8_t owned;  /* 0x08 */
} OwnPtr;
_Static_assert(offsetof(OwnPtr, ptr) == 4 && offsetof(OwnPtr, owned) == 8, "OwnPtr");

GAME_FN(0x5440d0, THISCALL, OwnPtr *, OwnedArray_MoveFrom, (OwnPtr *self, OwnPtr *other)) {
    if (self != other) {
        if (self->ptr != NULL && self->owned != 0) {
            CALL(Mem_Free, self->ptr);
            self->owned = 0;
        }
        self->ptr = NULL;
        self->ptr = other->ptr;
        self->owned = other->owned;
        other->owned = 0;
    }
    return self;
}

/* puts a fresh Mem_Alloc(size) block into self->data, releasing the old block if it was owned.
 * When self is the local stack buffer, the new block is not stored and gets freed again */
GAME_FN(0x549cf0, THISCALL, void, ByteArray_Alloc, (OwnedArray *self, uint32_t size)) {
    uint8_t stack_buffer[12]; /* only its address is compared, matching a local object of the caller */
    void *data = (void *)CALL(Mem_Alloc, size);

    if (self == (OwnedArray *)stack_buffer) {
        if (data != 0) CALL(Mem_Free, data);
        return;
    }
    if (self->data != 0 && self->owns != 0) {
        CALL(Mem_Free, self->data);
        self->owns = 0;
    }
    self->data = data;
    self->owns = 1;
}

/* destructor: resets the vtable, releases the owned buffer and clears the fields */
typedef struct IntArray IntArray;

struct IntArray {
    uint32_t *vtbl;   /* 0x00 */
    uint32_t *data;   /* 0x04 */
    uint8_t owned;    /* 0x08  whether data is owned and should be freed */
};
_Static_assert(offsetof(IntArray, data) == 4 && offsetof(IntArray, owned) == 8, "IntArray");

GAME_FN(0x549d50, THISCALL, uint32_t, IntArray_Destruct, (IntArray *self)) {
    uint32_t result = (uint32_t)self->data;
    self->vtbl = (uint32_t *)ADDR(IntArray_Vtable);
    if (result != 0 && self->owned != 0) {
        result = CALL(Mem_Free, result);
        self->owned = 0;
    }
    self->data = NULL;
    return result;
}

/* destructor: resets the vtable, releases the owned buffer and clears the fields */
typedef struct EntryArray EntryArray;

struct EntryArray {
    uint32_t *vtbl;   /* 0x00 */
    void *data;       /* 0x04 */
    uint8_t owned;    /* 0x08  whether data is owned and should be freed */
};
_Static_assert(offsetof(EntryArray, data) == 4 && offsetof(EntryArray, owned) == 8, "EntryArray");

GAME_FN(0x549d80, THISCALL, void, EntryArray_Destruct, (EntryArray *self)) {
    void *data = self->data;
    self->vtbl = (uint32_t *)ADDR(EntryArray_Vtable);
    if (data != NULL && self->owned != 0) {
        CALL(Mem_Free, data);
        self->owned = 0;
    }
    self->data = NULL;
}

/* destructor: destroys the string elements of the vector, frees the buffer and clears the fields.
 * The element count sits in the four bytes in front of the buffer. */
typedef struct VecHolder VecHolder;

struct VecHolder {
    void *vtbl;      /* 0x00 */
    void *data;      /* 0x04  allocated buffer (real start is data-4) */
    uint8_t owned;   /* 0x08  whether data is owned and should be freed */
};
_Static_assert(offsetof(VecHolder, data) == 4 && offsetof(VecHolder, owned) == 8, "VecHolder");

GAME_FN(0x549db0, THISCALL, void, NameArray_Destruct, (VecHolder *self)) {
    uint32_t data = (uint32_t)self->data;
    self->vtbl = (void *)ADDR(NameArray_Vtable);
    if (data != 0 && self->owned != 0) {
        CALL(Array_DestructEach, data, 0x10, *(uint32_t *)(data - 4), AT_RefString_Tidy);
        CALL(Mem_Free, data - 4);
        self->owned = 0;
    }
    self->data = NULL;
}

typedef struct BufOwner BufOwner;

struct BufOwner {
    uint32_t *vtbl;     /* 0x00 */
    void *buf;          /* 0x04 */
    uint8_t ownsBuf;    /* 0x08 */
};
_Static_assert(offsetof(BufOwner, buf) == 4 && offsetof(BufOwner, ownsBuf) == 8, "BufOwner");

/* destructor, then deletes the object itself when asked to */
GAME_FN(0x549e00, THISCALL, BufOwner *, EntryArray_Delete, (BufOwner *self, uint32_t flags)) {
    self->vtbl = (uint32_t *)ADDR(EntryArray_Vtable);
    if (self->buf != NULL && self->ownsBuf != 0) {
        CALL(Mem_Free, self->buf);
        self->ownsBuf = 0;
    }
    self->buf = NULL;
    if ((flags & 1) != 0) CALL(Mem_Free, self);
    return self;
}

typedef struct C54_Obj C54_Obj;

struct C54_Obj {
    uint32_t vtbl;   /* 0x00 */
    uint32_t ptr;    /* 0x04 */
    uint8_t  flag;   /* 0x08 */
};
_Static_assert(offsetof(C54_Obj, ptr) == 4 && offsetof(C54_Obj, flag) == 8, "C54_Obj");

/* destructor, then deletes the object itself when asked to. The element count sits in the
 * four bytes in front of the buffer. */
GAME_FN(0x549e50, THISCALL, void *, NameArray_Delete, (C54_Obj *self, uint32_t flags)) {
    uint32_t data = self->ptr;
    self->vtbl = ADDR(NameArray_Vtable);
    if (data != 0 && self->flag != 0) {
        CALL(Array_DestructEach, data, 0x10, *(uint32_t *)(data - 4), AT_RefString_Tidy);
        CALL(Mem_Free, data - 4);
        self->flag = 0;
    }
    self->ptr = 0;
    if (flags & 1) CALL(Mem_Free, self);
    return self;
}

/* Vector deleting destructor of strings. */
GAME_FN(0x549eb0, THISCALL, uint32_t, String_DeleteArray, (String *self, uint32_t flags)) {
    uint32_t mode = flags & 0xff;
    if (mode & 2) {
        /* an array: the element count sits in the four bytes before the first one */
        uint32_t base = (uint32_t)self - 4;
        CALL(Array_DestructEach, self, 0x10, FIELD(uint32_t, self, -4), AT_RefString_Tidy);
        if (mode & 1) {
            CALL(Mem_Free, base);
        }
        return base;
    }
    if (self->text != NULL) {
        uint32_t ref = (uint32_t)self->text - 1;
        uint8_t count = FIELD(uint8_t, self->text, -1);
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, ref);
        } else {
            FIELD(uint8_t, ref, 0) = (uint8_t)(count - 1);
        }
    }
    self->text = NULL;
    self->length = 0;
    self->room = 0;
    if (mode & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}

/* move-assign for an owning array: frees the old array (with element destructor loop) and takes ownership from source */
GAME_FN(0x549f30, THISCALL, OwnedArray *, NameArray_Take, (OwnedArray *self, OwnedArray *src)) {
    if (self != src) {
        uint8_t *old = self->data;
        if (old != NULL && self->owns != 0) {
            uint32_t count = *(uint32_t *)(old - 4);
            CALL(Array_DestructEach, old, 0x10, count, AT_RefString_Tidy);
            CALL(Mem_Free, old - 4);
            self->owns = 0;
        }
        self->data = NULL;
        self->data = src->data;
        self->owns = src->owns;
        src->owns = 0;
    }
    return self;
}

/* releases an owned array (vector deleting with element size 0x10) and clears the pointer */
GAME_FN(0x549f90, THISCALL, void, NameArray_Free, (OwnedArray *self)) {
    uint8_t *p = self->data;
    if (p != NULL && self->owns != 0) {
        uint32_t count = *(uint32_t *)(p - 4);
        CALL(Array_DestructEach, p, 0x10, count, AT_RefString_Tidy);
        CALL(Mem_Free, p - 4);
        self->owns = 0;
    }
    self->data = NULL;
}

GAME_EMPTY_INIT(0x549fd0, OwnedArray_StaticInit1)
