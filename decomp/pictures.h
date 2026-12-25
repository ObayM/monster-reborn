/* Drawing surfaces and lists of pictures */
#pragma once
#include "decomp.h"

#define VIRTUAL(p, off) FIELD(uint32_t, FIELD(uint32_t, p, 0), off)
struct rect { int left, top, right, bottom; };

/* what 417f40 does, written out where it's used: limits the index, has the picture loaded, and notes that it was just used */
static inline uint32_t picture(void *list, int *i)
{
    CALL_THIS(VIRTUAL(FIELD(uint32_t, list, 0x50), 0), FIELD(uint32_t, list, 0x50), i);
    CALL_THIS(VIRTUAL(list, 8), list, *i, -1);
    FIELD(uint32_t *, list, 0x28)[*i] = 0;
    return FIELD(uint32_t *, list, 0x60)[*i * 2 + 1];
}
#define PICTURE_SIZE(pic, w, h) do { uint32_t pic_ = pic; CALL_THIS(VIRTUAL(pic_, 0x38), pic_, w, h); } while (0)
#define DRAW_PICTURE(dst, pic, x, y, part) CALL_THIS(VIRTUAL(dst, 8), dst, pic, x, y, part, 0, 0)
#define DRAW_PART(dst, pic, x, y, part, size) CALL_THIS(VIRTUAL(dst, 0xc), dst, pic, x, y, part, size, 0)
#define DRAW_FADED(dst, pic, x, y, alpha, part, size) CALL_THIS(VIRTUAL(dst, 0x48), dst, pic, x, y, alpha, part, size, 0)
#define PICTURES (uint32_t)CardArt_MiniList   /* the cards' pictures */

/* 256 times a movement's progress after i of 128 steps, slow at both ends */
#define EASE(i) GAME_VAR(int, ADDR(Math_Cosines) + ((i) & 0x1ff) * 4)

/* makes the picture the size of the whole screen that held points to, if there's none yet */
static inline uint32_t whole_screen(uint8_t *held)
{
    if (!FIELD(uint32_t, held, 4)) {
        uint32_t made = CALL(Surface_MakeNew);
        CALL_THIS(VIRTUAL(held, 4), held);
        if (made) {
            FIELD(uint32_t, held, 4) = made;
            FIELD(void *, held, 0xc) = held;
            FIELD(void *, held, 8) = held;
        }
        CALL_THIS(VIRTUAL(FIELD(uint32_t, held, 4), 0x68), FIELD(uint32_t, held, 4), 800, 600, 0);
        FIELD(uint8_t, FIELD(uint32_t, held, 4), 0x7a) = 1;
    }
    return FIELD(uint32_t, held, 4);
}
