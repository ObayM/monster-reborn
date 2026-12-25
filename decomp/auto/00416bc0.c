#include "../pictures.h"

/* an entry of the layout table is x * 1000 + y */
static void split_xy(int *to, int entry)
{
    to[0] = entry / 1000;
    to[1] = entry % 1000;
}

/* picture(), not keeping the possibly limited index */
static uint32_t load_picture(uint8_t *list, int frame)
{
    return picture(list, &frame);
}

#define ENTRY(off) FIELD(int, FIELD(uint32_t, self, 0x28), off)

/* draws the two animated pieces of a panel, each moving the way its table entry says */
GAME_FN(0x416bc0, THISCALL, void, BustUpReaction_Draw, (uint8_t *self, uint32_t dst))
{
    if (self[0x1c]) {
        uint32_t screen = whole_screen((uint8_t *)((uint32_t)Game_Instance + 0x3b0));
        CALL_THIS(VIRTUAL(dst, 0xc), dst, screen, 0, 0, 0, 0, 0);
    }
    int origin = ENTRY(4), x0 = origin / 1000, y0 = origin % 1000;
    /* the corners of the quad are table lines 1, 2, 4 and 3, in that order */
    int quad[8], placed[8];
    split_xy(quad, ENTRY(0xc));
    split_xy(quad + 2, ENTRY(0x14));
    split_xy(quad + 4, ENTRY(0x24));
    split_xy(quad + 6, ENTRY(0x1c));
    for (int k = 0; k < 4; k++) {
        placed[k * 2] = quad[k * 2] + x0;
        placed[k * 2 + 1] = quad[k * 2 + 1] + y0;
    }
    uint8_t *list = self + 0x20;
    uint32_t first = CALL(ImageList_Get, list, 0);
    CALL(Surface_BlitQuad, dst, first, quad, placed, 0, 0, 4);

#define PUT(slot, pic, pos) CALL_THIS(VIRTUAL(dst, slot), dst, pic, (pos) / 1000 + x0, (pos) % 1000 + y0, 0, 0, 0)
/* draws picture number frame of the list where the table's line for it says */
#define PUT_FRAME(frame, pos) do { int i_ = frame; picture(list, &i_); PUT(0xc, FIELD(uint32_t *, list, 0x60)[i_ * 2 + 1], pos); } while (0)

    for (int part = 0; part < 2; part++) {
        int base = 6 + 3 * part, off = 0x28 + 0x18 * part;
        int entry = ENTRY(off + 4), kind = entry % 1000;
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
                pos = ENTRY(frame * 8 + 4);
                uint32_t pic = CALL(ImageList_Get, list, frame);
                PUT(0x4c, pic, pos);
            } else {
                pos = ENTRY(frame * 8 + 4);
                PUT_FRAME(frame, pos);
            }
            break;
        }
        case 10: case 3: case 8:
            /* 10 draws the piece two frames on first, then does what 3 and 8 do */
            for (int ahead = kind == 10 ? 2 : 0; ahead >= 0; ahead -= 2) {
                mid = (int)CALL(BustUpReaction_GetStepTime, self) / 2;
                mid = mid > 16 ? 16 : (int)CALL(BustUpReaction_GetStepTime, self) / 2;
                now = FIELD(int, self, 0x10) / 8;
                if (now < mid) continue;
                int count = ENTRY(off + 4) / 1000;
                if (count < 2) count = 2;
                int step = (now - mid) / 2;
                if (count - 1 < step) step = count - 1;
                frame = step + base + ahead;
                pos = ENTRY(frame * 8 + 4);
                PUT_FRAME(frame, pos);
            }
            break;
        case 4: {
            mid = (int)CALL(BustUpReaction_GetStepTime, self) / 2;
            now = FIELD(int, self, 0x10) / 8;
            if (now < mid) break;
            pos = ENTRY(off + 0xc);
            int i = base;
            picture(list, &i);
            PUT(0x4c, FIELD(uint32_t *, list, 0x60)[i * 2 + 1], pos);
            break;
        }
        case 5:
            for (int a = 0; a < 0x80; a += 0x40) {
                int h = FIELD(int, self, 0x10) / 2 + a, r = h & 0x7f;
                int alpha = EASE(((h * 2) & 0xff) - 0x80) >> 8, size = r + 0x80;
                int blend = EASE(r - 0x80) >> 8;
                int from = ENTRY(off + 0xc), to = ENTRY(off + 0x14);
                int x = ((from / 1000 * (0x100 - blend) + to / 1000 * blend) >> 8) + x0;
                int y = ((from % 1000 * (0x100 - blend) + to % 1000 * blend) >> 8) + y0;
                uint32_t pic = load_picture(list, base);
                int w, ht;
                PICTURE_SIZE(pic, &w, &ht);
                int sized[2] = { (w * size) >> 8, (ht * size) >> 8 };
                int i = base;
                picture(list, &i);
                DRAW_FADED(dst, FIELD(uint32_t *, list, 0x60)[i * 2 + 1], x - sized[0] / 2, y - sized[1] / 2, alpha, 0, sized);
            }
            break;
        case 6: {
            int i = base;
            if (FIELD(int, self, 0x10) < 0x200) {
                picture(list, &i);
                CALL(Surface_MixPolygon, dst, FIELD(uint32_t *, list, 0x60)[i * 2 + 1], FIELD(int, self, 0x10) / 2, quad, placed, 0, 0, 4);
            } else {
                picture(list, &i);
                CALL(Surface_BlitQuad, dst, FIELD(uint32_t *, list, 0x60)[i * 2 + 1], quad, placed, 0, 0, 4);
            }
            break;
        }
        case 7: {
            int j = (FIELD(int, self, 0x10) - 0x40) / 8 / 3;
            if (j < 0) break;
            frame = j + base;
            if (frame >= (int)CALL_THIS(VIRTUAL(list, 0x24), list) - 1) frame = CALL_THIS(VIRTUAL(list, 0x24), list) - 1;
            pos = ENTRY(frame * 8 + 4);
            PUT_FRAME(frame, pos);
            break;
        }
        case 11: {
            mid = (int)CALL(BustUpReaction_GetStepTime, self) / 2;
            mid = mid > 16 ? 16 : (int)CALL(BustUpReaction_GetStepTime, self) / 2;
            now = FIELD(int, self, 0x10) / 8;
            int k = now < mid ? (now << 8) / mid : 0x100, rest = 0x100 - k;
            uint8_t *line = (uint8_t *)FIELD(uint32_t, self, 0x28) + off + 8;
            int from = FIELD(int, line, 4), to = FIELD(int, line, 0xc);
            int x = (from / 1000 * rest + to / 1000 * k) >> 8;
            int y = (from % 1000 * rest + to % 1000 * k) >> 8;
            int clip[4] = { 0, 0, 800, from % 1000 + y0 };
            int i = base;
            picture(list, &i);
            CALL_THIS(VIRTUAL(dst, 0x4c), dst, FIELD(uint32_t *, list, 0x60)[i * 2 + 1], x + x0, y + y0, 0, 0, clip);
            break;
        }
        case 12: {
            int room = (int)CALL_THIS(VIRTUAL(list, 0x24), list) - 7 - 3 * part;
            int j = FIELD(int, self, 0x10) / 8 / 3;
            int step = j % (room + 1);
            if (step <= 0) break;
            frame = base + step;
            pos = ENTRY(frame * 8 + 4);
            PUT_FRAME(frame, pos);
            break;
        }
        case 13: {
            int w1, h1, w2, h2;
            uint32_t pic = load_picture(list, base);
            PICTURE_SIZE(pic, &w1, &h1);
            pic = load_picture(list, base + 1);
            PICTURE_SIZE(pic, &w2, &h2);
            int den = (int)CALL(BustUpReaction_GetStepTime, self) * 8;
            den = den < 0x100 ? 0x100 : (int)CALL(BustUpReaction_GetStepTime, self) * 8;
            int shown = (FIELD(int, self, 0x10) << 8) / den;
            if (shown > 0x100) shown = 0x100;
            if (!FIELD(uint32_t, self, 0xb0)) {
                CALL(SharedRef_NewSurface, self + 0xac);
                uint32_t made = FIELD(uint32_t, self, 0xb0);
                CALL_THIS(VIRTUAL(made, 0x68), made, w1, h1, 1);
            }
            int i = base + 1;
            picture(list, &i);
            CALL(Surface_BlitConvert, FIELD(uint32_t, self, 0xb0), FIELD(uint32_t *, list, 0x60)[i * 2 + 1], 0,
                      -((h2 - h1) * (0x100 - shown) / 256), 0, 0, 0);
            i = base;
            picture(list, &i);
            uint32_t made = FIELD(uint32_t, self, 0xb0);
            CALL_THIS(VIRTUAL(made, 0x94), made, FIELD(uint32_t *, list, 0x60)[i * 2 + 1], 0, 0xff, 0, 0xff, 0);
            CALL_THIS(VIRTUAL(dst, 0x4c), dst, FIELD(uint32_t, self, 0xb0), x0, y0, 0, 0, 0);
            break;
        }
        }
    }

    if (FIELD(int, self, 0x10) == 8) {
        CALL(Sound_Play, FIELD(uint32_t, self, 0x14), 0);
        return;
    }
    if (FIELD(uint32_t, self, 0x18) && (uint8_t)CALL(Audio_IsFinished, FIELD(uint32_t, self, 0x14))) {
        uint32_t next = FIELD(uint32_t, self, 0x18);
        FIELD(uint32_t, self, 0x14) = next;
        FIELD(uint32_t, self, 0x18) = 0;
        CALL(Sound_Play, next, 0);
        return;
    }
    if (FIELD(int, self, 0x10) >= 0x100 && (uint8_t)CALL(Audio_IsFinished, FIELD(uint32_t, self, 0x14))) {
        self[4] = 0;
        if (self[0x1c]) {
            uint32_t owner = DuelTransition_Instance;
            if (owner) FIELD(uint8_t, owner, 5) = 0;
        }
    }
}
