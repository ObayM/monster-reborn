/* Default drawing methods of surfaces */
#include "../pixels.h"
#include "../types/surface.h"

/* destructor: sets vtable, destroys member at +0x80, then calls base destructor */
GAME_FN(0x41aad0, THISCALL, uint32_t, TextSprite_Destruct, (uint32_t *self)) {
    *self = (ADDR(TextLayoutRef_BaseVtable) + 0x30);
    CALL(Font_Destruct, (uint8_t *)self + 0x80);
    return CALL(Surface_Destruct, self);
}

/* always 0 */
GAME_FN(0x41ab30, THISCALL, uint32_t, Surface_ReturnZero,
        (uint8_t *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)) {
    return 0;
}

/* Uses the source's own alpha if it has any, the color key if not. */
GAME_FN(0x41ab40, THISCALL, uint32_t, Surface_DrawAuto,
        (Surface *self, Surface *source, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6)) {
    uint32_t has_alpha = VCALL(source, SURFACE_HAS_ALPHA);
    if ((uint8_t)has_alpha == 0)
        return VCALL(self, SURFACE_COPY_KEYED, source, arg2, arg3, arg4, arg5, arg6);
    return VCALL(self, 0x28, source, arg2, arg3, arg4, arg5, arg6);
}

/* full alpha draws plain, otherwise keyed or alpha drawing depending on the source */
GAME_FN(0x41ab90, THISCALL, uint32_t, Surface_DrawFaded,
        (Surface *self, Surface *source, uint32_t x, uint32_t y, int32_t alpha, uint32_t arg5, uint32_t arg6, uint32_t arg7)) {
    if (alpha >= 0xff)
        return VCALL(self, 0x4c, source, x, y, arg5, arg6, arg7);
    uint32_t source_has_alpha = VCALL(source, SURFACE_HAS_ALPHA) & 0xff;
    if (source_has_alpha == 0)
        return VCALL(self, 0x10, source, x, y, alpha, arg5, arg6, arg7);
    return VCALL(self, 0x20, source, x, y, alpha, arg5, arg6, arg7);
}

GAME_FN(0x41ac10, CDECLCALL, uint32_t, Surface_GetKind, (void)) {
    return 3;
}

/* forwards three byte-sized arguments packed into one dword to vtable slot 0x70 */
GAME_FN(0x41ac20, THISCALL, uint32_t, Surface_SetKeyBytes, (Surface *self, uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint32_t packed = (arg1 & 0xff) | ((arg2 & 0xff) << 8) | ((arg3 & 0xff) << 16);
    return VCALL(self, SURFACE_SET_KEY_COLOR, packed);
}

GAME_FN(0x41ac50, THISCALL, uint32_t, Surface_GetKeyPixel, (Surface *self)) {
    return self->key_pixel;
}

GAME_FN(0x41ac60, THISCALL, uint32_t, Surface_DrawMixed,
        (Surface *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7)) {
    return VCALL(self, SURFACE_MIX_ALPHA, a1, a2, a3, a4, a5, a6, a7);
}

/* Alpha taken from the blue channel; rect gives the source area, NULL the whole surface */
GAME_FN(0x41ac90, THISCALL, uint32_t, Surface_AlphaFromBlueAt,
        (void *self, uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t mode, uint32_t *rect)) {
    uint32_t fn;
    uint32_t src_left, src_top;

    if (rect == NULL) {
        fn = FIELD(uint32_t, FIELD(uint32_t, self, 0), 0x98);
        return CALL_THIS(fn, self, x, y, width, height, mode, 0u, 0u, 0u, 0u, 0u);
    }

    src_top = rect[1];
    src_left = rect[0];
    fn = FIELD(uint32_t, FIELD(uint32_t, self, 0), 0x98);
    return CALL_THIS(fn, self, x, y, width, height, mode, src_left, src_top, rect, 0u, 0u);
}

GAME_FN(0x41ad00, THISCALL, uint32_t, Surface_HasFileName, (Surface *self)) {
    return self->file_name.length != 0;
}

GAME_FN(0x41ad10, THISCALL, uint8_t, Surface_HasAlpha, (Surface *self)) {
    return self->has_alpha;
}

GAME_FN(0x41ad20, THISCALL, uint32_t, Surface_BlitConvertThunk,
        (uint8_t *self, uint8_t *src, int32_t x, int32_t y, uint32_t srcRect, uint32_t sizePtr, uint32_t clipRect)) {
    return CALL(Surface_BlitConvert, self, src, x, y, srcRect, sizePtr, clipRect);
}

/* forwarder preserving the this pointer and forwarding six stack arguments */
GAME_FN(0x41ad50, THISCALL, uint32_t, Surface_CopyKeyedThunk, (Surface *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)) {
    return CALL(Surface_CopyKeyed, self, a1, a2, a3, a4, a5, a6);
}

/* forwards a fill-rect call with self still in ECX */
GAME_FN(0x41ad80, THISCALL, uint32_t, Surface_FillRectThunk, (Surface *self, uint32_t param)) {
    return CALL(Surface_FillRect, self, param);
}

/* always returns 1 */
GAME_FN(0x41ad90, STDCALL, uint32_t, Surface_ReturnOne, (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8)) {
    return 1;
}

/* forwards seven arguments to the keyed mix method */
GAME_FN(0x41ada0, THISCALL, uint32_t, Surface_DrawKeyed,
        (Surface *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)) {
    return VCALL(self, SURFACE_MIX_KEYED, a1, a2, a3, a4, a5, a6, a7);
}

/* forwards to the plain blitter at vtable slot SURFACE_MIX, with seven arguments */
GAME_FN(0x41add0, THISCALL, uint32_t, Surface_DrawPlain,
        (Surface *self, uint32_t a1, uint32_t a2, uint32_t a3,
         uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)) {
    return VCALL(self, SURFACE_MIX, a1, a2, a3, a4, a5, a6, a7);
}

/* forwards six arguments to the mix with the surface's own alpha */
GAME_FN(0x41ae00, THISCALL, uint32_t, Surface_DrawOwnAlpha,
        (Surface *self, uint32_t a1, uint32_t a2, uint32_t a3,
         uint32_t a4, uint32_t a5, uint32_t a6)) {
    return VCALL(self, SURFACE_MIX_OWN_ALPHA, a1, a2, a3, a4, a5, a6);
}

/* forwards four arguments plus three zeroes to the alpha mix method */
GAME_FN(0x41ae30, THISCALL, uint32_t, Surface_DrawAlpha, (Surface *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    return VCALL(self, SURFACE_MIX_ALPHA, a1, a2, a3, a4, 0, 0, 0);
}

GAME_DELETE(0x41ae60, TextSprite_Delete, TextSprite_Destruct)
