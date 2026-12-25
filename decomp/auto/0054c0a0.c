#include "../types/movie.h"

typedef struct LocalRect LocalRect;
struct LocalRect {
    int32_t left;   /* 0x00 */
    int32_t top;    /* 0x04 */
    int32_t right;  /* 0x08 */
    int32_t bottom; /* 0x0c */
};
_Static_assert(offsetof(LocalRect, left) == 0 && offsetof(LocalRect, top) == 4 &&
               offsetof(LocalRect, right) == 8 && offsetof(LocalRect, bottom) == 0xc, "LocalRect");

/* creates the frame the movie is drawn into, sized to the video stream's format */
GAME_FN(0x54c0a0, THISCALL, uint32_t, Movie_CreateFrame, (Movie *self))
{
    uint32_t video = self->video;
    uint32_t video_vtbl = FIELD(uint32_t, video, 0);
    CALL_STD(FIELD(uint32_t, video_vtbl, 0), video, ADDR(Movie_IidIDirectDrawMediaStream), &self->ddraw_video);

    /* a format description, its size goes first */
    uint32_t desc[27];
    volatile uint32_t *word = (volatile uint32_t *)desc;
    for (int32_t i = 0; i < 27; ++i) {
        word[i] = 0;
    }
    word[0] = 0x6c;

    uint32_t format_obj = self->ddraw_video;
    uint32_t format_vtbl = FIELD(uint32_t, format_obj, 0);
    CALL_STD(FIELD(uint32_t, format_vtbl, 0x24), format_obj, desc, 0, 0, 0);

    uint32_t height = word[2];
    uint32_t width = word[3];
    self->frame_width = width;
    self->frame_height = height;

    volatile LocalRect rect;
    WIN32(SetRect, &rect, 0, 0, width, height);

    CALL(Surface_SetSystemMemory, &self->frame, 1);

    int32_t width_px = (int32_t)((uint32_t)rect.right - (uint32_t)rect.left);
    if (width_px > 0) {
        int32_t height_px = (int32_t)((uint32_t)rect.bottom - (uint32_t)rect.top);
        if (height_px > 0) {
            Surface *frame = &self->frame;
            CALL_THIS(FIELD(uint32_t, frame->vtbl, 0x68), frame,
                      self->frame_width, self->frame_height, 0);

            uint32_t ddraw_video = self->ddraw_video;
            uint32_t ddraw_vtbl = FIELD(uint32_t, ddraw_video, 0);

            uint32_t ddraw = CALL(Surface_GetDirectDraw, frame);

            ddraw_video = self->ddraw_video;
            CALL_STD(FIELD(uint32_t, ddraw_vtbl, 0x34), ddraw_video, ddraw, &rect, 1, &self->sample);

            CALL(Canvas_SetUseDib, FIELD(uint32_t, self, 0x11c), 1);

            uint32_t frame_height = self->frame_height;
            uint32_t ref_vtbl = FIELD(uint32_t, self->unknown_114, 0);
            uint32_t frame_width = self->frame_width;
            CALL_THIS(FIELD(uint32_t, ref_vtbl, 0x68), self->unknown_114, frame_width, frame_height, 0);

            self->active = 1;
            self->ready = 1;
            return 0;
        }
    }

    self->ready = 0;
    self->active = 0;
    return 0;
}
