#include "../types/bust_up.h"
#include "../pictures.h"
#include "../types/surface.h"

/* an entry of the layout table is x * 1000 + y */
static void split_xy(int *to, int entry)
{
    to[0] = entry / 1000;
    to[1] = entry % 1000;
}

/* the surface of picture i, once it has been loaded */
static uint32_t image_at(uint8_t *list, int i)
{
    return (uint32_t)((OwnedPtr *)((Layout *)list)->list.images.first)[i].ptr;
}

/* picture(), not keeping the possibly limited index */
static uint32_t load_picture(uint8_t *list, int frame)
{
    return picture(list, &frame);
}

/* the layout table has one line per picture, each 8 bytes with the number in the second half */
typedef struct TableLine {
    uint32_t unknown_00;
    int32_t value;
} TableLine;
#define LINE(n) (((TableLine *)self->pictures.list.names)[n].value)

/* draws the two animated pieces of a panel, each moving the way its table entry says */
GAME_FN(0x416bc0, THISCALL, void, BustUpReaction_Draw, (BustUpReaction *self, Surface *dst))
{
    if (self->blocking) {
        uint32_t screen = whole_screen((uint8_t *)((uint32_t)Game_Instance + 0x3b0));
        VCALL(dst, SURFACE_DRAW, screen, 0, 0, 0, 0, 0);
    }
    int origin = LINE(0), x0 = origin / 1000, y0 = origin % 1000;
    /* the corners of the quad are table lines 1, 2, 4 and 3, in that order */
    int quad[8], placed[8];
    split_xy(quad, LINE(1));
    split_xy(quad + 2, LINE(2));
    split_xy(quad + 4, LINE(4));
    split_xy(quad + 6, LINE(3));
    for (int k = 0; k < 4; k++) {
        placed[k * 2] = quad[k * 2] + x0;
        placed[k * 2 + 1] = quad[k * 2 + 1] + y0;
    }
    uint8_t *list = (uint8_t *)&self->pictures;
    uint32_t first = CALL(ImageList_Get, list, 0);
    CALL(Surface_BlitQuad, dst, first, quad, placed, 0, 0, 4);

#define PUT(slot, pic, pos) VCALL(dst, slot, pic, (pos) / 1000 + x0, (pos) % 1000 + y0, 0, 0, 0)
/* draws picture number frame of the list where the table's line for it says */
#define PUT_FRAME(frame, pos) \
    do { int i_ = frame; picture(list, &i_); PUT(SURFACE_DRAW, image_at(list, i_), pos); } while (0)

    for (int part = 0; part < 2; part++) {
        int base = 6 + 3 * part;
        int entry = LINE(base - 1), kind = entry % 1000;
        int mid, now, frame, pos;
        switch (kind) {
        case 1: case 2: case 9: {
            uint32_t time = Game_FrameCount;
            int shake[4] = { -1, 0, 1, 0 };
            int step = shake[(time >> 1) & 3];
            if (kind == 2) {
                if (time & 0x18) break;
            } else if (kind == 9) {
                step = time & 0x18 ? 1 : -step;
            }
            if (step < 0) break;
            frame = base + step;
            if (entry / 1000) {
                pos = LINE(frame);
                uint32_t pic = CALL(ImageList_Get, list, frame);
                PUT(0x4c, pic, pos);
            } else {
                pos = LINE(frame);
                PUT_FRAME(frame, pos);
            }
            break;
        }
        case 10: case 3: case 8:
            /* 10 draws the piece two frames on first, then does what 3 and 8 do */
            for (int ahead = kind == 10 ? 2 : 0; ahead >= 0; ahead -= 2) {
                mid = (int)CALL(BustUpReaction_GetStepTime, self) / 2;
                mid = mid > 16 ? 16 : (int)CALL(BustUpReaction_GetStepTime, self) / 2;
                now = self->time / 8;
                if (now < mid) continue;
                int count = LINE(base - 1) / 1000;
                if (count < 2) count = 2;
                int step = (now - mid) / 2;
                if (count - 1 < step) step = count - 1;
                frame = step + base + ahead;
                pos = LINE(frame);
                PUT_FRAME(frame, pos);
            }
            break;
        case 4: {
            mid = (int)CALL(BustUpReaction_GetStepTime, self) / 2;
            now = self->time / 8;
            if (now < mid) break;
            pos = LINE(base);
            int i = base;
            picture(list, &i);
            PUT(0x4c, image_at(list, i), pos);
            break;
        }
        case 5:
            for (int a = 0; a < 0x80; a += 0x40) {
                int h = self->time / 2 + a, r = h & 0x7f;
                int alpha = EASE(((h * 2) & 0xff) - 0x80) >> 8, size = r + 0x80;
                int blend = EASE(r - 0x80) >> 8;
                int from = LINE(base), to = LINE(base + 1);
                int x = ((from / 1000 * (0x100 - blend) + to / 1000 * blend) >> 8) + x0;
                int y = ((from % 1000 * (0x100 - blend) + to % 1000 * blend) >> 8) + y0;
                uint32_t pic = load_picture(list, base);
                int w, ht;
                VCALL(pic, SURFACE_GET_SIZE, &w, &ht);
                int sized[2] = { (w * size) >> 8, (ht * size) >> 8 };
                int i = base;
                picture(list, &i);
                VCALL(dst, SURFACE_DRAW_FADED, image_at(list, i), x - sized[0] / 2, y - sized[1] / 2, alpha, 0, sized, 0);
            }
            break;
        case 6: {
            int i = base;
            if (self->time < 0x200) {
                picture(list, &i);
                CALL(Surface_MixPolygon, dst, image_at(list, i), self->time / 2, quad, placed, 0, 0, 4);
            } else {
                picture(list, &i);
                CALL(Surface_BlitQuad, dst, image_at(list, i), quad, placed, 0, 0, 4);
            }
            break;
        }
        case 7: {
            int j = (self->time - 0x40) / 8 / 3;
            if (j < 0) break;
            frame = j + base;
            if (frame >= (int)VCALL(list, 0x24) - 1) frame = VCALL(list, 0x24) - 1;
            pos = LINE(frame);
            PUT_FRAME(frame, pos);
            break;
        }
        case 11: {
            mid = (int)CALL(BustUpReaction_GetStepTime, self) / 2;
            mid = mid > 16 ? 16 : (int)CALL(BustUpReaction_GetStepTime, self) / 2;
            now = self->time / 8;
            int k = now < mid ? (now << 8) / mid : 0x100, rest = 0x100 - k;
            int from = LINE(base), to = LINE(base + 1);
            int x = (from / 1000 * rest + to / 1000 * k) >> 8;
            int y = (from % 1000 * rest + to % 1000 * k) >> 8;
            int clip[4] = { 0, 0, 800, from % 1000 + y0 };
            int i = base;
            picture(list, &i);
            VCALL(dst, 0x4c, image_at(list, i), x + x0, y + y0, 0, 0, clip);
            break;
        }
        case 12: {
            int room = (int)VCALL(list, 0x24) - 7 - 3 * part;
            int j = self->time / 8 / 3;
            int step = j % (room + 1);
            if (step <= 0) break;
            frame = base + step;
            pos = LINE(frame);
            PUT_FRAME(frame, pos);
            break;
        }
        case 13: {
            int w1, h1, w2, h2;
            uint32_t pic = load_picture(list, base);
            VCALL(pic, SURFACE_GET_SIZE, &w1, &h1);
            pic = load_picture(list, base + 1);
            VCALL(pic, SURFACE_GET_SIZE, &w2, &h2);
            int den = (int)CALL(BustUpReaction_GetStepTime, self) * 8;
            den = den < 0x100 ? 0x100 : (int)CALL(BustUpReaction_GetStepTime, self) * 8;
            int shown = (self->time << 8) / den;
            if (shown > 0x100) shown = 0x100;
            if (!(uint32_t)self->picture.obj) {
                CALL(SharedRef_NewSurface, &self->picture);
                uint32_t made = (uint32_t)self->picture.obj;
                VCALL(made, SURFACE_CREATE_CLEARED, w1, h1, 1);
            }
            int i = base + 1;
            picture(list, &i);
            CALL(Surface_BlitConvert, (uint32_t)self->picture.obj, image_at(list, i), 0,
                      -((h2 - h1) * (0x100 - shown) / 256), 0, 0, 0);
            i = base;
            picture(list, &i);
            uint32_t made = (uint32_t)self->picture.obj;
            VCALL(made, 0x94, image_at(list, i), 0, 0xff, 0, 0xff, 0);
            VCALL(dst, 0x4c, (uint32_t)self->picture.obj, x0, y0, 0, 0, 0);
            break;
        }
        }
    }

    if (self->time == 8) {
        CALL(Sound_Play, self->sound, 0);
        return;
    }
    if (self->next_sound && (uint8_t)CALL(Audio_IsFinished, self->sound)) {
        uint32_t next = self->next_sound;
        self->sound = next;
        self->next_sound = 0;
        CALL(Sound_Play, next, 0);
        return;
    }
    if (self->time >= 0x100 && (uint8_t)CALL(Audio_IsFinished, self->sound)) {
        self->active = 0;
        if (self->blocking) {
            uint32_t owner = DuelTransition_Instance;
            if (owner) *(uint8_t *)(owner + 5) = 0;
        }
    }
}
