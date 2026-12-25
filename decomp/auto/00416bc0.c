#include "../pictures.h"

/* the table's entries are x * 1000 + y */
static void split_416bc0(int *to, int v)
{
    to[0] = v / 1000;
    to[1] = v % 1000;
}

static uint32_t picture_416bc0(uint8_t *list, int frame)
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
    int q[8], p[8];
    split_416bc0(q, ENTRY(0xc));
    split_416bc0(q + 2, ENTRY(0x14));
    split_416bc0(q + 4, ENTRY(0x24));
    split_416bc0(q + 6, ENTRY(0x1c));
    for (int k = 0; k < 4; k++) {
        p[k * 2] = q[k * 2] + x0;
        p[k * 2 + 1] = q[k * 2 + 1] + y0;
    }
    uint8_t *list = self + 0x20;
    uint32_t first = CALL(ImageList_Get, list, 0);
    CALL(Surface_BlitQuad, dst, first, q, p, 0, 0, 4);

#define PUT(slot, pic, v) CALL_THIS(VIRTUAL(dst, slot), dst, pic, (v) / 1000 + x0, (v) % 1000 + y0, 0, 0, 0)
/* draws picture number frame of the list where the table's line for it says */
#define PUT_FRAME(frame, v) do { int i_ = frame; picture(list, &i_); PUT(0xc, FIELD(uint32_t *, list, 0x60)[i_ * 2 + 1], v); } while (0)

    for (int part = 0; part < 2; part++) {
        int base = 6 + 3 * part, off = 0x28 + 0x18 * part;
        int entry = ENTRY(off + 4), kind = entry % 1000;
        int m, t, frame, v;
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
                v = FIELD(int, FIELD(uint32_t, self, 0x28), frame * 8 + 4);
                uint32_t pic = CALL(ImageList_Get, list, frame);
                PUT(0x4c, pic, v);
            } else {
                v = FIELD(int, FIELD(uint32_t, self, 0x28), frame * 8 + 4);
                PUT_FRAME(frame, v);
            }
            break;
        }
        case 10: case 3: case 8:
            /* 10 draws the piece two frames on first, then does what 3 and 8 do */
            for (int ahead = kind == 10 ? 2 : 0; ahead >= 0; ahead -= 2) {
                m = (int)CALL(BustUpReaction_GetStepTime, self) / 2;
                m = m > 16 ? 16 : (int)CALL(BustUpReaction_GetStepTime, self) / 2;
                t = FIELD(int, self, 0x10) / 8;
                if (t < m) continue;
                int most = ENTRY(off + 4) / 1000;
                if (most < 2) most = 2;
                int step = (t - m) / 2;
                if (most - 1 < step) step = most - 1;
                frame = step + base + ahead;
                v = FIELD(int, FIELD(uint32_t, self, 0x28), frame * 8 + 4);
                PUT_FRAME(frame, v);
            }
            break;
        case 4: {
            m = (int)CALL(BustUpReaction_GetStepTime, self) / 2;
            t = FIELD(int, self, 0x10) / 8;
            if (t < m) break;
            v = ENTRY(off + 0xc);
            int i = base;
            picture(list, &i);
            PUT(0x4c, FIELD(uint32_t *, list, 0x60)[i * 2 + 1], v);
            break;
        }
        case 5:
            for (int a = 0; a < 0x80; a += 0x40) {
                int h = FIELD(int, self, 0x10) / 2 + a, r = h & 0x7f;
                int e1 = EASE(((h * 2) & 0xff) - 0x80) >> 8, size = r + 0x80;
                int e2 = EASE(r - 0x80) >> 8;
                int from = ENTRY(off + 0xc), to = ENTRY(off + 0x14);
                int x = ((from / 1000 * (0x100 - e2) + to / 1000 * e2) >> 8) + x0;
                int y = ((from % 1000 * (0x100 - e2) + to % 1000 * e2) >> 8) + y0;
                uint32_t pic = picture_416bc0(list, base);
                int w, ht;
                PICTURE_SIZE(pic, &w, &ht);
                int sized[2] = { (w * size) >> 8, (ht * size) >> 8 };
                int i = base;
                picture(list, &i);
                DRAW_FADED(dst, FIELD(uint32_t *, list, 0x60)[i * 2 + 1], x - sized[0] / 2, y - sized[1] / 2, e1, 0, sized);
            }
            break;
        case 6: {
            int i = base;
            if (FIELD(int, self, 0x10) < 0x200) {
                picture(list, &i);
                CALL(Surface_MixPolygon, dst, FIELD(uint32_t *, list, 0x60)[i * 2 + 1], FIELD(int, self, 0x10) / 2, q, p, 0, 0, 4);
            } else {
                picture(list, &i);
                CALL(Surface_BlitQuad, dst, FIELD(uint32_t *, list, 0x60)[i * 2 + 1], q, p, 0, 0, 4);
            }
            break;
        }
        case 7: {
            int j = (FIELD(int, self, 0x10) - 0x40) / 8 / 3;
            if (j < 0) break;
            frame = j + base;
            if (frame >= (int)CALL_THIS(VIRTUAL(list, 0x24), list) - 1) frame = CALL_THIS(VIRTUAL(list, 0x24), list) - 1;
            v = FIELD(int, FIELD(uint32_t, self, 0x28), frame * 8 + 4);
            PUT_FRAME(frame, v);
            break;
        }
        case 11: {
            m = (int)CALL(BustUpReaction_GetStepTime, self) / 2;
            m = m > 16 ? 16 : (int)CALL(BustUpReaction_GetStepTime, self) / 2;
            t = FIELD(int, self, 0x10) / 8;
            int k = t < m ? (t << 8) / m : 0x100, rest = 0x100 - k;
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
            v = FIELD(int, FIELD(uint32_t, self, 0x28), frame * 8 + 4);
            PUT_FRAME(frame, v);
            break;
        }
        case 13: {
            int w1, h1, w2, h2;
            uint32_t pic = picture_416bc0(list, base);
            PICTURE_SIZE(pic, &w1, &h1);
            pic = picture_416bc0(list, base + 1);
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
