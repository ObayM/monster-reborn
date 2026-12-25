/* DirectDraw object, clipper, color depth */
#include "../decomp.h"

GAME_EMPTY_INIT(0x4a5f80, FileFinder_StaticInit2)

/* constructor: sets vtable, then either clears field 4 or initializes via DirectDraw_Create depending on Com_InitThread */
typedef struct Obj Obj;

struct Obj {
    void **vtbl;    /* 0x00 */
    uint32_t field4; /* 0x04 */
};
_Static_assert(offsetof(Obj, field4) == 4, "Obj");

GAME_FN(0x4a5fb0, THISCALL, Obj *, DirectDraw_Construct, (Obj *self, uint32_t arg)) {
    self->vtbl = (void **)ADDR(DirectDraw_Vtable);
    if (CALL(Com_InitThread) != 0) {
        self->field4 = 0;
    } else {
        CALL(DirectDraw_Create, self, arg);
    }
    return self;
}

GAME_DELETE(0x4a5ff0, DirectDraw_Delete, DirectDraw_Destruct)

/* destructor: installs the vtable, releases DirectDraw, then tail-calls the base destructor */
GAME_FN(0x4a6010, THISCALL, uint32_t, DirectDraw_Destruct, (uint32_t *self)) {
    *self = ADDR(DirectDraw_Vtable);
    CALL(DirectDraw_Release, self);
    return CALL_THIS(AT_Com_ReleaseThread, self);
}

/* CoCreateInstance a COM object into this+4, then call its vtable slot 0x48; if anything fails the pointer is cleared and 1 returned */
GAME_FN(0x4a6020, THISCALL, uint32_t, DirectDraw_Create, (uint32_t self, uint32_t flag)) {
    uint32_t *com = (uint32_t *)(self + 4);
    uint32_t hr = WIN32(CoCreateInstance, ADDR(Com_ClsidDirectDraw), 0, 7, ADDR(Com_IidDirectDraw), com);
    if (hr != 0) {
        *com = 0;
        return 1;
    }
    uint32_t **iface = (uint32_t **)*com;
    if ((flag & 0xff) != 0) {
        if (CALL_STD(iface[0][0x48 / 4], iface, 2) == 0) {
            return 0;
        }
        iface = (uint32_t **)*com;
    }
    if (CALL_STD(iface[0][0x48 / 4], iface, 0) == 0) {
        return 0;
    }
    *com = 0;
    return 1;
}

/* releases the COM interface pointer at offset 4 and sets it to NULL */
GAME_FN(0x4a6080, THISCALL, uint32_t, DirectDraw_Release, (void *self)) {
    void *iface = FIELD(void *, self, 4);
    if (iface) {
        uint32_t *vtbl = *(uint32_t **)iface;
        CALL_STD(vtbl[2], iface);
        FIELD(void *, self, 4) = NULL;
    }
    return 0;
}

/* returns a lazily-initialized global, initializing it once when it is still -1 */
GAME_FN(0x4a60a0, CDECLCALL, int32_t, Display_GetColorDepth, (void)) {
    if (Display_ColorDepth == -1) {
        CALL(Display_ReadColorDepth);
    }
    return Display_ColorDepth;
}

/* reads the screen depth (planes times bits per pixel) into Display_ColorDepth, retrying once after a second if it came out zero */
GAME_FN(0x4a60c0, CDECLCALL, uint32_t, Display_ReadColorDepth, (void)) {
    uint32_t hdc = WIN32(GetDC, 0);
    int32_t bits_pixel = (int32_t)WIN32(GetDeviceCaps, hdc, 0xe);
    int32_t planes = (int32_t)WIN32(GetDeviceCaps, hdc, 0xc);
    Display_ColorDepth = bits_pixel * planes;
    if (Display_ColorDepth == 0) {
        WIN32(Sleep, 1000);
        bits_pixel = (int32_t)WIN32(GetDeviceCaps, hdc, 0xe);
        planes = (int32_t)WIN32(GetDeviceCaps, hdc, 0xc);
        Display_ColorDepth = bits_pixel * planes;
    }
    return WIN32(ReleaseDC, 0, hdc);
}

/* classify a DirectDraw surface's pixel format via GetSurfaceDesc: returns 2..8 for known formats, 1 for unknown or failure, -1 for NULL */
GAME_FN(0x4a6120, CDECLCALL, int32_t, Surface_GetPixelFormatType, (uint32_t *surf)) {
    if (surf == NULL) {
        return -1;
    }
    uint32_t desc[27];
    desc[0] = 0x6c;
    for (int i = 1; i < 27; i++) {
        desc[i] = 0;
    }
    desc[26] = 0x1000;
    if (CALL_STD(((uint32_t *)*surf)[0x58 / 4], surf, desc) != 0) {
        return 1;
    }
    uint32_t red_mask = desc[22];
    uint32_t green_mask = desc[23];
    uint32_t blue_mask = desc[24];
    switch (desc[21]) {
    case 8:
        return 2;
    case 0x10:
        if (red_mask == 0xf800 && green_mask == 0x7e0 && blue_mask == 0x1f) return 3;
        if (red_mask == 0x7c00 && green_mask == 0x3e0 && blue_mask == 0x1f) return 4;
        break;
    case 0x18:
        if (red_mask == 0xff0000 && green_mask == 0xff00 && blue_mask == 0xff) return 5;
        if (red_mask == 0xff && green_mask == 0xff00 && blue_mask == 0xff0000) return 6;
        break;
    case 0x20:
        if (red_mask == 0xff0000 && green_mask == 0xff00 && blue_mask == 0xff) return 7;
        if (red_mask == 0xff && green_mask == 0xff00 && blue_mask == 0xff0000) return 8;
        break;
    }
    return 1;
}

/* Releases a COM-style interface pointer stored at offset 4 and nulls it. */
typedef struct InterfaceHolder InterfaceHolder;

struct InterfaceHolder {
    uint32_t vtbl;        /* 0x00 */
    void* iface;          /* 0x04 */
};
_Static_assert(offsetof(InterfaceHolder, iface) == 4, "InterfaceHolder");

GAME_FN(0x4a62c0, THISCALL, void, Clipper_Release, (InterfaceHolder* self)) {
    void* iface = self->iface;
    if (iface) {
        uint32_t *vtbl = *(uint32_t **)iface;
        CALL_STD(vtbl[2], iface);
        self->iface = NULL;
    }
}

/* constructor: installs the vtable at Clipper_Vtable and clears the field at +0x04 */
GAME_FN(0x4a62e0, THISCALL, void *, Clipper_Construct, (void *self)) {
    *(uint32_t *)self = ADDR(Clipper_Vtable);
    *(uint32_t *)((char *)self + 4) = 0;
    return self;
}

/* scalar deleting destructor: destroys the object, optionally frees its storage */
GAME_FN(0x4a62f0, THISCALL, uint32_t *, Clipper_Delete, (uint32_t *self, uint8_t flags)) {
    CALL(Clipper_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}

/* sets the object's vtable to the derived class and tail-calls the release/destructor */
GAME_FN(0x4a6310, THISCALL, uint32_t, Clipper_Destruct, (uint32_t *self)) {
    self[0] = ADDR(Clipper_Vtable);
    return CALL(Clipper_Release, self);
}
