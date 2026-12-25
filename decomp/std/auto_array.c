/* Arrays that free themselves */
#include "../decomp.h"

/* resets the vtable and releases a flagged resource held by the object */
typedef struct Obj Obj;

struct Obj {
    void *vtbl;      /* 0x00 */
    void *resource;  /* 0x04 */
    uint8_t owned;   /* 0x08 */
};

GAME_FN(0x477700, THISCALL, uint32_t, AutoArray_DestructBase, (Obj *self)) {
    uint32_t resource = (uint32_t)self->resource;
    uint32_t result = resource;

    self->vtbl = (void *)ADDR(AutoArray_BaseVtable);

    if (resource != 0 && self->owned != 0) {
        result = CALL(Mem_Free, resource);
        self->owned = 0;
    }
    self->resource = NULL;
    return result;
}

/* releases the owned object (when flagged) and resets this object's vtable */
typedef struct ArrayRef ArrayRef;

struct ArrayRef {
    uint32_t vtbl;     /* 0x00 */
    uint32_t obj;      /* 0x04 */
    uint8_t  owns;     /* 0x08 */
};
_Static_assert(offsetof(ArrayRef, obj) == 4 && offsetof(ArrayRef, owns) == 8, "ArrayRef");

GAME_FN(0x477cb0, THISCALL, void, AutoArray_Destruct, (ArrayRef *self)) {
    uint32_t obj = self->obj;
    self->vtbl = ADDR(AutoArray_Vtable);
    if (obj != 0 && self->owns != 0) {
        CALL(Mem_Free, obj);
        self->owns = 0;
    }
    self->obj = 0;
}

typedef struct RefObj RefObj;

struct RefObj {
    uint32_t vtbl;   /* 0x00 */
    void *ptr;       /* 0x04 */
    uint8_t owned;   /* 0x08 */
};
_Static_assert(offsetof(RefObj, ptr) == 4 && offsetof(RefObj, owned) == 8, "RefObj");

/* releases the owned object, resets the vtable, and frees the wrapper itself when the delete flag is set */
GAME_FN(0x477ce0, THISCALL, uint32_t, AutoArray_DeleteBase, (RefObj *self, uint32_t flags)) {
    void *obj = self->ptr;
    self->vtbl = ADDR(AutoArray_BaseVtable);
    if (obj != NULL && self->owned != 0) {
        CALL(Mem_Free, obj);
        self->owned = 0;
    }
    self->ptr = NULL;
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}

/* scalar deleting destructor: restores vtable, frees owned buffer, optionally frees self */
GAME_FN(0x477df0, THISCALL, uint32_t *, AutoArray_Delete, (uint32_t *self, uint32_t flags)) {
    uint32_t buffer = self[1];
    self[0] = ADDR(AutoArray_Vtable);
    if (buffer != 0 && FIELD(uint8_t, self, 0x8) != 0) {
        CALL(Mem_Free, buffer);
        FIELD(uint8_t, self, 0x8) = 0;
    }
    self[1] = 0;
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}

/* releases the held resource if owned, then clears the pointer */
GAME_FN(0x477e70, THISCALL, void, AutoArray_Free, (uint8_t *self)) {
    uint32_t buffer = FIELD(uint32_t, self, 4);
    if (buffer != 0 && FIELD(uint8_t, self, 8) != 0) {
        CALL(Mem_Free, buffer);
        FIELD(uint8_t, self, 8) = 0;
    }
    FIELD(uint32_t, self, 4) = 0;
}

/* initializes a small object: sets vtable, stores a field, and sets a byte flag to 1 */
GAME_FN(0x478480, THISCALL, uint32_t, AutoArray_Construct, (void *self, uint32_t value)) {
    FIELD(uint32_t, self, 0x0) = ADDR(AutoArray_Vtable);
    FIELD(uint32_t, self, 0x4) = value;
    FIELD(uint8_t, self, 0x8) = 1;
    return (uint32_t)self;
}

/* Shape of the caller's auto array: the element buffer at +4 and a flag saying this object owns it at +8. */
typedef struct AutoArray {
    uint32_t head;       /* 0x00 not touched here */
    uint32_t buffer;     /* 0x04 the element memory */
    uint8_t owned;       /* 0x08 set while buffer came from Mem_Alloc */
} AutoArray;

/* Frees the old buffer, stores a fresh one for count 32-bit elements and marks it owned.
 * When the caller passed the empty temporary that sits at this same stack slot, the new buffer is freed again instead. */
GAME_FN(0x47f8d0, THISCALL, void, AutoArray_Allocate, (AutoArray *array, int32_t count)) {
    uint8_t empty[12];
    uint32_t buffer = CALL(Mem_Alloc, count * 4);
    int on_stack = (uint8_t *)array == empty;
    if (!on_stack) {
        if (array->buffer != 0 && array->owned != 0) {
            CALL(Mem_Free, array->buffer);
            array->owned = 0;
        }
        array->buffer = buffer;
        array->owned = 1;
    }
    if (buffer != 0 && on_stack) {
        CALL(Mem_Free, buffer);
    }
}
