/* Making new surfaces, drawing aligned */
#include "../types/canvas.h"
#include "../pictures.h"
#include "../types/surface.h"

/* always 0 */
GAME_FN(0x54d6a0, THISCALL, uint32_t, Stub_ReturnZero, (uint8_t *self, uint32_t arg)) {
    return 0;
}

GAME_EMPTY_INIT(0x54d6b0, SurfaceFactory_StaticInit1)
GAME_EMPTY_INIT(0x54d6e0, SurfaceFactory_StaticInit2)

/* constructs the global surface factory and puts its cleanup on the exit list */
GAME_FN(0x54d710, CDECLCALL, uint32_t, SurfaceFactory_StaticInit, (void)) {
    CALL(SurfaceFactory_ConstructGlobal);
    return CALL(SurfaceFactory_AtExit);
}

/* constructs the global surface factory's shared holder: no owner, no flag */
GAME_FN(0x54d720, CDECLCALL, uint32_t, SurfaceFactory_ConstructGlobal, (void)) {
    return CALL(SurfaceFactoryRef_Construct, &Surface_FactoryRef, 0, 0);
}

/* registers the routine at SurfaceFactory_StaticDestruct with the game's exit/cleanup handler */
GAME_FN(0x54d730, CDECLCALL, uint32_t, SurfaceFactory_AtExit, (void)) {
    return CALL(Exit_Register, AT_SurfaceFactory_StaticDestruct);
}

/* destroys the global surface factory once, guarded by a flag byte */
GAME_FN(0x54d740, THISCALL, uint8_t, SurfaceFactory_StaticDestruct, (void *self)) {
    uint8_t *done = &SurfaceFactory_StaticGuard;
    if (*done & 1) {
        return 1;
    }
    *done |= 1;
    return (uint8_t)CALL(SurfaceFactoryRef_Destruct, &Surface_FactoryRef);
}

/* A new empty surface from the override factory, or by the screen mode. */
GAME_FN(0x54d760, CDECLCALL, uint32_t, Surface_MakeNew, (void)) {
    uint32_t factory = Surface_Factory;
    if (factory) {
        return VCALL(factory, 0);
    }

    uint32_t kind = CALL(ThreadTable_GetDisplayKind);
    if (kind == 2) {
        uint32_t ref = CALL(Mem_Alloc, sizeof(CanvasRef));
        if (ref) {
            return CALL(CanvasRef_Construct, ref);
        }
    } else if (kind == 3) {
        uint32_t surface = CALL(Mem_Alloc, sizeof(Surface));
        if (surface) {
            return CALL(Surface_Construct, surface);
        }
    }
    return 0;
}

/* Draws a picture centered or by one of its corners. */
GAME_FN(0x54d820, THISCALL, uint32_t, Surface_DrawAt,
        (void *self, void *image, uint32_t x, uint32_t y, uint32_t mode, uint32_t alpha))
{
    if (image == NULL) {
        return 0xffffffffu;
    }

    /* the size call fills these in; they start out as this and the image, as in the original */
    uint32_t width = (uint32_t)self;
    uint32_t height = (uint32_t)image;
    VCALL(image, SURFACE_GET_SIZE, &width, &height);

    switch (mode) {
    case 0:
        x -= (uint32_t)((int32_t)width >> 1);
        y -= (uint32_t)((int32_t)height >> 1);
        break;
    case 1:
        break;
    case 2:
        x -= width;
        break;
    case 3:
        y -= height;
        break;
    case 4:
        x -= width;
        y -= height;
        break;
    default:
        return 0xfffffffeu;
    }

    return DRAW_FADED(self, image, x, y, alpha, 0, 0);
}

/* A shared reference to a new surface holding a copy of this one. */
GAME_FN(0x54d940, THISCALL, uint32_t, Surface_CopyShared, (Surface *self, SharedRef *out)) {
    /* the original's frame: room for the copy's size, a flag and a reference that holds the copy */
    struct {
        uint32_t spare;     /* 0x00 */
        uint32_t height;    /* 0x04 */
        uint32_t width;     /* 0x08 */
        uint32_t ready;     /* 0x0c  the frame reference holds the copy */
        SharedRef holder;   /* 0x10 */
    } *frame = (void *)guest_frame();

    frame->ready = 0;
    frame->holder.obj = (Surface *)CALL(Surface_MakeNew);

    /* a reference of our own on the frame that holds the copy first, so a failure leaves nothing behind */
    frame->holder.vtbl = ADDR(LayerRef_Vtable);
    frame->holder.prev = &frame->holder;
    frame->holder.next = &frame->holder;

    /* the size of this surface, remembered for the new one */
    VCALL(self, SURFACE_GET_SIZE, &frame->width, &frame->height);

    Surface *copy = frame->holder.obj;
    VCALL(copy, SURFACE_CREATE_CLEARED, frame->width, frame->height, 0);

    copy = frame->holder.obj;
    VCALL(copy, SURFACE_DRAW, self, 0, 0, 0, 0, 0);

    SharedRef *next = frame->holder.next;
    out->vtbl = ADDR(LayerRef_Vtable);
    if (next) {
        out->next = &frame->holder;
        SharedRef *prev = frame->holder.prev;
        out->prev = prev;
        prev->next = out;
        next = frame->holder.next;
        frame->holder.prev = out;
    } else {
        out->next = NULL;
        out->prev = NULL;
    }

    copy = frame->holder.obj;
    frame->ready = 1;
    out->obj = copy;
    frame->holder.vtbl = ADDR(LayerRef_Vtable);

    /* the frame reference lets go again: out is what keeps the copy alive */
    if (next) {
        if (next == &frame->holder) {
            if (copy) {
                VCALL(copy, SURFACE_DELETE, 1);
            }
        } else {
            SharedRef *prev = frame->holder.prev;
            next->prev = prev;
            prev->next = frame->holder.next;
        }
    }
    return (uint32_t)out;
}

GAME_REF_CONSTRUCT(0x54da70, SurfaceFactoryRef_Construct, SurfaceFactoryRef_Vtable)

/* Lets go of the object: frees it if this was the last sharer, otherwise just unlinks from the ring. */
GAME_FN(0x54daa0, THISCALL, void, SurfaceFactoryRef_Destruct, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = ADDR(SurfaceFactoryRef_Vtable);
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

/* shared-pointer style release: the last owner on the ring frees the object */
GAME_FN(0x54db00, THISCALL, void, SurfaceFactoryRef_Release, (SharedRef *self)) {
    if (!self->next) {
        self->obj = NULL;
        return;
    }
    if (self->next == self) {
        CALL(Mem_Free, self->obj);
        self->prev = NULL;
        self->next = NULL;
        self->obj = NULL;
        return;
    }
    self->next->prev = self->prev;
    self->prev->next = self->next;
    self->prev = NULL;
    self->next = NULL;
    self->obj = NULL;
}

GAME_DELETE(0x54db50, SurfaceFactoryRef_Delete, SurfaceFactoryRef_Destruct)
GAME_EMPTY_INIT(0x54db70, SurfaceFactory_StaticInit3)

/* forwards this to a helper, then tail-calls the finalizer */
GAME_FN(0x54dba0, THISCALL, uint32_t, SpareVector_StaticInit, (void *self)) {
    CALL(SpareVector_ConstructGlobal, self);
    return CALL(SpareVector_AtExit);
}

/* stores the high byte of this at SpareVector_Object and clears the three dwords after it */
GAME_FN(0x54dbb0, THISCALL, void, SpareVector_ConstructGlobal, (void *self)) {
    GAME_VAR(uint8_t, ADDR(SpareVector_Object)) = (uint8_t)((uintptr_t)self >> 24);
    SpareVector_Begin = 0;
    SpareVector_End = 0;
    SpareVector_CapEnd = 0;
}

/* registers SpareVector_StaticDestruct with the runtime, like atexit */
GAME_FN(0x54dbd0, CDECLCALL, uint32_t, SpareVector_AtExit, (void)) {
    return CALL(Exit_Register, AT_SpareVector_StaticDestruct);
}

/* one-shot teardown of a global object array: destroys each object, frees the array, resets globals */
GAME_FN(0x54dbe0, CDECLCALL, void, SpareVector_StaticDestruct, (void)) {
    uint8_t flag = SpareVector_Ready;
    if (flag & 1) {
        return;
    }
    uint32_t first = SpareVector_Begin;
    uint32_t last = SpareVector_End;
    SpareVector_Ready = flag | 1;
    while (first != last) {
        uint32_t vtbl = *(uint32_t *)first;
        CALL_THIS(*(uint32_t *)vtbl, (void *)first, 0);
        first += 0x10;
    }
    CALL(Mem_Free, SpareVector_Begin);
    SpareVector_Begin = 0;
    SpareVector_End = 0;
    SpareVector_CapEnd = 0;
}
