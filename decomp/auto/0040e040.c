#include "../pictures.h"

typedef struct BlitRect BlitRect;
struct BlitRect {
    int32_t left;   /* 0x00 */
    int32_t top;    /* 0x04 */
    int32_t right;  /* 0x08 */
    int32_t bottom; /* 0x0c */
};
_Static_assert(offsetof(BlitRect, left) == 0x00 && offsetof(BlitRect, top) == 0x04 &&
               offsetof(BlitRect, right) == 0x08 && offsetof(BlitRect, bottom) == 0x0c, "BlitRect");

/* draws the phase-scrolled strips: blits the layout's tile picture onto the strip, wrapping
 * around the strip's bottom edge, then mixes the strip into the requested picture */
GAME_FN(0x40e040, THISCALL, uint32_t, AffectMarks_DrawStrips, (uint8_t *self, uint32_t picture)) {
    uint32_t strip_width, strip_height, tile_width;
    int32_t tile_height;
    uint32_t slot;
    uint32_t vtbl;
    uint32_t ref_obj;
    uint32_t slot_flags;
    uint32_t images;
    uint32_t image;
    uint32_t picture_slot;
    uint32_t picture_index;
    int32_t phase;
    int32_t divisor;
    int32_t offset;
    int32_t top_offset;
    int32_t bottom_offset;
    int32_t offset_end;
    int32_t wrap_y;
    BlitRect strip_rect;
    BlitRect wrap_rect;

    vtbl = FIELD(uint32_t, self, 0xa4);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x38), self + 0xa4,
              (uint32_t)&strip_width, (uint32_t)&strip_height);

    ref_obj = FIELD(uint32_t, self, 0x68);
    slot = 0;
    vtbl = FIELD(uint32_t, (uint8_t *)ref_obj, 0x00);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x00), (uint8_t *)ref_obj,
              (uint32_t)&slot);

    vtbl = FIELD(uint32_t, self, 0x18);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x08), self + 0x18,
              slot, 0xffffffff);

    slot_flags = FIELD(uint32_t, self, 0x40);
    FIELD(uint32_t, (uint8_t *)slot_flags, slot * 4) = 0;

    images = FIELD(uint32_t, self, 0x78);
    image = FIELD(uint32_t, (uint8_t *)images, slot * 8 + 4);
    vtbl = FIELD(uint32_t, (uint8_t *)image, 0x00);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x38), (uint8_t *)image,
              (uint32_t)&tile_width, (uint32_t)&tile_height);

    phase = FIELD(int32_t, self, 0x10);
    divisor = tile_height;
    strip_rect.left = 0;
    offset = phase / 8;
    top_offset = offset % divisor;

    strip_rect.right = (int32_t)strip_width;
    strip_rect.top = top_offset;

    offset_end = (int32_t)((uint32_t)offset + strip_height);
    bottom_offset = offset_end % divisor;
    strip_rect.bottom = bottom_offset;

    if (bottom_offset < top_offset) {
        ref_obj = FIELD(uint32_t, self, 0x68);
        wrap_rect.right = (int32_t)strip_width;
        wrap_rect.left = 0;
        wrap_rect.top = 0;
        wrap_rect.bottom = bottom_offset;

        slot = 0;
        vtbl = FIELD(uint32_t, (uint8_t *)ref_obj, 0x00);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x00), (uint8_t *)ref_obj,
                  (uint32_t)&slot);

        vtbl = FIELD(uint32_t, self, 0x18);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x08), self + 0x18,
                  slot, 0xffffffff);

        slot_flags = FIELD(uint32_t, self, 0x40);
        FIELD(uint32_t, (uint8_t *)slot_flags, slot * 4) = 0;

        wrap_y = (int32_t)((uint32_t)tile_height - (uint32_t)strip_rect.top);
        images = FIELD(uint32_t, self, 0x78);
        image = FIELD(uint32_t, (uint8_t *)images, slot * 8 + 4);

        CALL(Surface_BlitConvert, self + 0xa4, image, 0, (uint32_t)wrap_y,
                  (uint32_t)&wrap_rect, 0, 0);

        strip_rect.bottom = tile_height;
    }

    ref_obj = FIELD(uint32_t, self, 0x68);
    slot = 0;
    vtbl = FIELD(uint32_t, (uint8_t *)ref_obj, 0x00);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x00), (uint8_t *)ref_obj,
              (uint32_t)&slot);

    vtbl = FIELD(uint32_t, self, 0x18);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x08), self + 0x18,
              slot, 0xffffffff);

    slot_flags = FIELD(uint32_t, self, 0x40);
    FIELD(uint32_t, (uint8_t *)slot_flags, slot * 4) = 0;

    images = FIELD(uint32_t, self, 0x78);
    image = FIELD(uint32_t, (uint8_t *)images, slot * 8 + 4);
    CALL(Surface_BlitConvert, self + 0xa4, image, 0, 0, (uint32_t)&strip_rect, 0, 0);

    picture_slot = picture;
    ref_obj = FIELD(uint32_t, self, 0x68);
    vtbl = FIELD(uint32_t, (uint8_t *)ref_obj, 0x00);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x00), (uint8_t *)ref_obj,
              (uint32_t)&picture_slot);

    picture_index = picture_slot;
    vtbl = FIELD(uint32_t, self, 0x18);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x08), self + 0x18,
              picture_index, 0xffffffff);

    slot_flags = FIELD(uint32_t, self, 0x40);
    FIELD(uint32_t, (uint8_t *)slot_flags, picture_index * 4) = 0;

    images = FIELD(uint32_t, self, 0x78);
    vtbl = FIELD(uint32_t, self, 0xa4);
    image = FIELD(uint32_t, (uint8_t *)images, picture_index * 8 + 4);

    return CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x94), self + 0xa4,
                     image, 0, 0xff, 0, 0xff, 0);
}
