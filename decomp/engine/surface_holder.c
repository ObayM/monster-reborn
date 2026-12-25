/* Wrapper that owns a surface and forwards to it */
#include "../types/canvas.h"

GAME_FN(0x45ae90, CDECLCALL, uint32_t, Surface_ReturnTwo, (void)) {
    return 2;
}

/* Calls the first virtual method of the object held by a shared reference, passing a copy of a string. */
GAME_FN(0x45aea0, THISCALL, uint32_t, ImageLoader_Load,
        (uint32_t self, uint32_t str_alloc, uint32_t str_text, uint32_t str_length, uint32_t str_room, uint32_t param)) {
    uint32_t source[4];
    uint32_t copy[4];
    source[0] = str_alloc;
    source[1] = str_text;
    source[2] = str_length;
    source[3] = str_room;

    CALL(String_CopyConstruct, (uint32_t)copy, (uint32_t)source);

    uint32_t *object = (uint32_t *)CALL(SharedRef_GetObject, self + 4);
    uint32_t result = CALL_THIS(*(uint32_t *)object[0], object, copy[0], copy[1], copy[2], copy[3], param);

    Text_Release((void *)source[1]);
    return result;
}

/* thunk: forwards two arguments to a method on the object at holder+8 */
GAME_FN(0x45af40, THISCALL, uint32_t, Holder_CreateCleared, (uint32_t holder, uint32_t a1, uint32_t a2, uint32_t a3)) {
    (void)a3;
    return CALL(Canvas_CreateCleared, FIELD(void *, holder, 8), a1, a2);
}

GAME_FN(0x45af60, THISCALL, uint32_t, Holder_ReleaseSurface, (uint8_t *holder)) {
    return CALL(Canvas_Release, FIELD(void *, holder, 8));
}

/* forwards to the object stored at holder+8; callers only use the returned flag */
GAME_FN(0x45af70, THISCALL, uint8_t, Holder_GetFlag, (uint8_t *holder)) {
    return (uint8_t)CALL(Canvas_IsLoaded, FIELD(void *, holder, 8));
}

GAME_FN(0x45af80, THISCALL, uint32_t, Holder_SetColorAt, (uint8_t *holder, int32_t x, int32_t y)) {
    return CALL(Canvas_SetKeyFromPixel, FIELD(void *, holder, 8), x, y);
}

GAME_FN(0x45afa0, THISCALL, uint32_t, Holder_SetColor, (uint8_t *holder, uint32_t a1, uint32_t a2, uint32_t a3)) {
    return CALL(Canvas_SetKeyColor, FIELD(void *, holder, 8), a1, a2, a3);
}

/* forwards six arguments to the virtual method at vtable offset 0x38 of the object at holder+8 */
GAME_FN(0x45afc0, THISCALL, uint32_t, Holder_CallSlot38,
        (uint8_t *holder, uint32_t a1, uint32_t a2, uint32_t a3,
         uint32_t a4, uint32_t a5, uint32_t a6)) {
    return VCALL(FIELD(void *, holder, 8), 0x38, a1, a2, a3, a4, a5, a6);
}

/* forwards eight arguments to the virtual method at vtable offset 0x34 of the object at holder+8 */
GAME_FN(0x45aff0, THISCALL, uint32_t, Holder_CallSlot34,
        (uint8_t *holder, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8)) {
    return VCALL(FIELD(void *, holder, 8), 0x34, a1, a2, a3, a4, a5, a6, a7, a8);
}

/* forwards six arguments to the virtual method at vtable offset 0x94 of the object at holder+8 */
GAME_FN(0x45b030, THISCALL, uint32_t, Holder_CallSlot94,
        (uint8_t *holder, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)) {
    return VCALL(FIELD(void *, holder, 8), 0x94, a1, a2, a3, a4, a5, a6);
}

/* forwards two arguments to the virtual method at vtable offset 0xdc of the object at holder+8 */
GAME_FN(0x45b060, THISCALL, uint32_t, Holder_CallSlotDC, (uint8_t *holder, uint32_t a1, uint32_t a2)) {
    return VCALL(FIELD(void *, holder, 8), 0xdc, a1, a2);
}

/* forwards three arguments to the virtual method at vtable offset 0x98 of the object at holder+8 */
GAME_FN(0x45b080, THISCALL, uint32_t, Holder_CallSlot98, (uint8_t *holder, uint32_t a1, uint32_t a2, uint32_t a3)) {
    return VCALL(FIELD(void *, holder, 8), 0x98, a1, a2, a3);
}

/* forwards two arguments to the virtual method at vtable offset 0xd0 of the object at holder+8 */
GAME_FN(0x45b0a0, THISCALL, uint32_t, Holder_CallSlotD0, (uint8_t *holder, uint32_t a1, uint32_t a2)) {
    return VCALL(FIELD(void *, holder, 8), 0xd0, a1, a2);
}

/* forwards one argument to the virtual method at vtable offset 0xd4 of the object at holder+8 */
GAME_FN(0x45b0c0, THISCALL, uint32_t, Holder_CallSlotD4, (uint8_t *holder, uint32_t a1))
{
    return VCALL(FIELD(void *, holder, 8), 0xd4, a1);
}

/* forwards two arguments to the virtual method at vtable offset 0xd8 of the object held at this+8 */
GAME_FN(0x45b0e0, THISCALL, uint32_t, Holder_CallSlotD8, (void *self, uint32_t a, uint32_t b)) {
    void *obj = FIELD(void *, self, 8);
    return VCALL(obj, 0xd8, a, b);
}

/* forwards one argument to the virtual method at vtable offset 0xe0 of the object held at this+8 */
GAME_FN(0x45b100, THISCALL, uint32_t, Holder_CallSlotE0, (void *self, uint32_t arg)) {
    void *obj = FIELD(void *, self, 8);
    return VCALL(obj, 0xe0, arg);
}

/* forwards two output parameters to the Canvas held at this+8 */
GAME_FN(0x45b120, THISCALL, uint32_t, Holder_GetSize, (void *self, uint32_t *out_width, uint32_t *out_height)) {
    Canvas *canvas = FIELD(Canvas *, self, 8);
    return CALL(Canvas_GetSize, canvas, out_width, out_height);
}

/* tail-forwards to the virtual method at vtable offset 0x8c of the object held at this+8, no stack arguments */
GAME_FN(0x45b140, THISCALL, uint32_t, Holder_CallSlot8C, (void *self)) {
    void *obj = FIELD(void *, self, 8);
    return VCALL(obj, 0x8c);
}

/* forwards six arguments to the virtual method at vtable offset 0x88 of the object held at this+8 */
GAME_FN(0x45b150, THISCALL, uint32_t, Holder_CallSlot88,
        (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)) {
    void *obj = FIELD(void *, self, 8);
    return VCALL(obj, 0x88, a1, a2, a3, a4, a5, a6);
}

/* forwards seven arguments to the virtual method at vtable offset 0x84 of the object held at this+8 */
GAME_FN(0x45b180, THISCALL, uint32_t, Holder_CallSlot84,
        (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)) {
    void *obj = FIELD(void *, self, 8);
    return VCALL(obj, 0x84, a1, a2, a3, a4, a5, a6, a7);
}

/* forwards six arguments to the virtual method at vtable offset 4 of the object held at this+8 */
typedef struct Forwarder Forwarder;

struct Forwarder {
    uint32_t pad0;   /* 0x00 */
    uint32_t pad4;   /* 0x04 */
    void *target;    /* 0x08 */
};
_Static_assert(offsetof(Forwarder, target) == 8, "Forwarder");

GAME_FN(0x45b1c0, THISCALL, uint32_t, Holder_CallSlot04,
        (Forwarder *self, uint32_t a1, uint32_t a2, uint32_t a3,
         uint32_t a4, uint32_t a5, uint32_t a6)) {
    return VCALL(self->target, 0x04, a1, a2, a3, a4, a5, a6);
}

/* forwards six arguments to the virtual method at vtable offset 0x08 (slot 2) of the object held at this+8 */
GAME_FN(0x45b1f0, THISCALL, uint32_t, Holder_CallSlot08,
        (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)) {
    void *obj = FIELD(void *, self, 8);
    return VCALL(obj, 0x08, a1, a2, a3, a4, a5, a6);
}

/* forwards eight arguments to the virtual method at vtable offset 0x14 of the object held at this+8 */
GAME_FN(0x45b220, THISCALL, uint32_t, Holder_CallSlot14,
        (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8)) {
    void *obj = FIELD(void *, self, 8);
    return VCALL(obj, 0x14, a1, a2, a3, a4, a5, a6, a7, a8);
}

/* forwards eight arguments to the virtual method at vtable offset 0x18 of the object held at this+8 */
GAME_FN(0x45b260, THISCALL, uint32_t, Holder_CallSlot18,
        (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8)) {
    void *obj = FIELD(void *, self, 8);
    return VCALL(obj, 0x18, a1, a2, a3, a4, a5, a6, a7, a8);
}

/* forwards drawing parameters to a virtual method with a replicated color byte and complementary alpha */
GAME_FN(0x45b2a0, THISCALL, uint32_t, Holder_DrawLevel24, (uint32_t *self, uint32_t target, uint32_t x, uint32_t y, uint32_t shade)) {
    uint32_t color = ((shade << 8) | shade) << 8 | shade;
    uint32_t alpha = 0xffffffu - color;

    return CALL_THIS(*(uint32_t *)(*(uint32_t *)self + 0x24), self, target, x, y, alpha, color, 0, 0, 0);
}

/* Fills the whole surface (rect NULL) with color -1 on the object stored at this->0x08 */
GAME_FN(0x45b2e0, THISCALL, uint32_t, Holder_FillWhite, (uint8_t *self, int32_t *rect)) {
    return CALL(Canvas_FillRect, FIELD(Canvas *, self, 8), -1, rect);
}

/* forwards two arguments to the virtual method at offset 0xe4 of the object stored at this+8 */
GAME_FN(0x45b360, THISCALL, uint32_t, Holder_CallSlotE4, (uint8_t *self, uint32_t arg1, uint32_t arg2)) {
    void *obj = FIELD(void *, self, 8);
    return VCALL(obj, 0xe4, arg1, arg2);
}
