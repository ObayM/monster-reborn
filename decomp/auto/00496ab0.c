#include "../types/canvas.h"

/* Allocates/creates the pixel buffer (DIB section or heap) for a bitmap surface and sets up its row table and rect info */
GAME_FN(0x496ab0, THISCALL, uint32_t, Canvas_Create, (Canvas *self, int32_t width, int32_t height)) {
    uint32_t bmi[11];
    uint32_t hdc, dc;
    uint32_t i, row;
    uint32_t *rect;
    uint32_t *locked;
    int32_t k;

    CALL(Canvas_Release, self);
    if (!(width > 0) || !(height > 0)) {
        return 1;
    }

    for (k = 0; k < 11; k++) {
        bmi[k] = 0;
    }
    if (self->use_dib != 0) {
        bmi[0] = 0x28;
        bmi[1] = (uint32_t)width;
        bmi[2] = (uint32_t)(-height);
        bmi[3] = 0x00200001;    /* 1 plane, 32 bits per pixel */
        bmi[4] = 0;
        hdc = WIN32(GetDC, 0);
        self->bitmap = WIN32(CreateDIBSection, hdc, (uint32_t)bmi, 0, (uint32_t)&self->pixels, 0, 0);
        WIN32(ReleaseDC, 0, hdc);
        if (self->bitmap == 0) {
            return 1;
        }
        dc = WIN32(CreateCompatibleDC, 0);
        self->dc = dc;
        WIN32(SelectObject, dc, self->bitmap);
    } else {
        row = CALL(Mem_Alloc, (uint32_t)(width * height * 4 + 7));
        self->memory = (void *)row;
        self->pixels = (uint32_t *)((row + 7) & 0xfffffff8u);
    }

    rect = &self->clip_left;
    WIN32(SetRect, (uint32_t)rect, 0, 0, (uint32_t)width, (uint32_t)height);
    self->pitch = self->clip_right << 2;
    CALL(AutoArray_Allocate, (uint8_t *)&self->rows, height);

    row = (uint32_t)self->pixels;
    for (i = 0; (int32_t)i < height; i++) {
        ((uint32_t *)self->rows.data)[i] = row;
        row += self->pitch;
    }

    self->locked_pixels = self->pixels;
    self->locked_pitch = self->pitch;

    locked = self->locked_rect;
    locked[0] = rect[0];
    locked[1] = rect[1];
    locked[2] = rect[2];
    int32_t clip_bottom = rect[3];
    self->ready = 1;
    self->unknown_4c = 0;
    locked[3] = clip_bottom;
    return 0;
}
