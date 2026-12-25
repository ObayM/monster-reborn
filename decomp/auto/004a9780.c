#include "../decomp.h"

typedef struct {
    uint32_t left;   /* 0x00 */
    uint32_t top;    /* 0x04 */
    uint32_t right;  /* 0x08 */
    uint32_t bottom; /* 0x0c */
} Rect32;

typedef struct {
    uint32_t x; /* 0x00 */
    uint32_t y; /* 0x04 */
} Point32;

typedef struct {
    uint32_t hdc;           /* 0x00 */
    uint32_t fErase;        /* 0x04 */
    Rect32 rcPaint;         /* 0x08 */
    uint32_t fRestore;      /* 0x18 */
    uint32_t fIncUpdate;    /* 0x1c */
    uint8_t rgbReserved[32];/* 0x20 */
} PaintStruct32;

typedef struct {
    uint8_t tag;      /* 0x00 */
    uint8_t pad[3];   /* 0x01 */
    uint32_t begin;   /* 0x04 */
    uint32_t end;     /* 0x08 */
    uint32_t cap;     /* 0x0c */
} PaintEnumCtx;

_Static_assert(offsetof(Rect32, top) == 4 && offsetof(Rect32, right) == 8 &&
               offsetof(Rect32, bottom) == 0xc && sizeof(Rect32) == 0x10, "Rect32");
_Static_assert(offsetof(Point32, y) == 4 && sizeof(Point32) == 8, "Point32");
_Static_assert(offsetof(PaintStruct32, fErase) == 4 &&
               offsetof(PaintStruct32, rcPaint) == 8 &&
               offsetof(PaintStruct32, fRestore) == 0x18 &&
               offsetof(PaintStruct32, fIncUpdate) == 0x1c &&
               offsetof(PaintStruct32, rgbReserved) == 0x20 &&
               sizeof(PaintStruct32) == 0x40, "PaintStruct32");
_Static_assert(offsetof(PaintEnumCtx, tag) == 0 &&
               offsetof(PaintEnumCtx, pad) == 1 &&
               offsetof(PaintEnumCtx, begin) == 4 &&
               offsetof(PaintEnumCtx, end) == 8 &&
               offsetof(PaintEnumCtx, cap) == 0xc &&
               sizeof(PaintEnumCtx) == 0x10, "PaintEnumCtx");

/* window message handler; paints and enumerates invalid regions on WM_PAINT */
GAME_FN(0x4a9780, THISCALL, uint32_t, WindowProc_4a9780,
        (uint8_t *self, uint32_t hwnd, uint32_t msg, uint32_t wparam, uint32_t lparam)) {
    if (msg <= 0x1c) {
        if (msg == 0x1c) {
            if (wparam != 0) {
                FIELD(uint8_t, self, 0x1e0) = 1;
            }
        }
        else if (msg == 0x0f) {
            if (hwnd == FIELD(uint32_t, self, 0x1b4)) {
                PaintStruct32 ps = {0};
                Rect32 rc;

                CALL_STD(GAME_VAR(uint32_t, 0x5da284), FIELD(uint32_t, self, 0x1b4), &ps);

                rc.left = ps.rcPaint.left;
                rc.top = ps.rcPaint.top;
                rc.right = ps.rcPaint.right;
                rc.bottom = ps.rcPaint.bottom;

                CALL_STD(GAME_VAR(uint32_t, 0x5da280), FIELD(uint32_t, self, 0x1b4), &ps);

                if (FIELD(uint8_t, self, 0x1e0) != 0) {
                    uint32_t thread = CALL(ThreadTable_FindCurrent_494680);
                    if ((uint8_t)CALL(MessagePump_493d50, (void *)thread) == 0) {
                        return 0;
                    }
                    CALL(sub_4a8d50, self);
                    FIELD(uint8_t, self, 0x1e0) = 0;
                }

                if ((uint8_t)CALL(sub_494030) == 0) {
                    CALL(Display_Present, self, &rc);
                    return 0;
                }

                if (FIELD(uint8_t, self, 0x230) != 0) {
                    uint32_t dy = FIELD(uint32_t, self, 0x1b8);
                    rc.top += dy;
                    rc.bottom += dy;
                }

                uint8_t *sub = (uint8_t *)self + 0x1e4;
                uint8_t *vec = sub + 0x3c;

                FIELD(uint32_t, sub, 0x34) = 0;
                CALL(Vec16_Erase, vec,
                          FIELD(uint32_t, vec, 0x04),
                          FIELD(uint32_t, vec, 0x08));

                CALL(RectList_AddMerge, sub,
                          rc.left, rc.top, rc.right, rc.bottom, 5);

                PaintEnumCtx ctx;
                ctx.tag = (uint8_t)hwnd;
                ctx.pad[0] = 0;
                ctx.pad[1] = 0;
                ctx.pad[2] = 0;
                ctx.begin = 0;
                ctx.end = 0;
                ctx.cap = 0;

                if ((uint8_t)CALL(ScanWindows_4a9670, self, &ctx) != 0) {
                    CALL(Display_Present, self, &rc);
                    CALL(sub_54a2d0, ctx.begin);
                    return 0;
                }

                int32_t count = 0;
                if (ctx.begin != 0) {
                    count = ((int32_t)(ctx.end - ctx.begin)) >> 4;
                }

                if (count > 0) {
                    uint8_t *entries = (uint8_t *)ctx.begin;
                    uint32_t off = 0;

                    while (count > 0) {
                        Point32 pt;
                        pt.x = FIELD(uint32_t, entries, off + 0x00);
                        pt.y = FIELD(uint32_t, entries, off + 0x04);

                        CALL_STD(GAME_VAR(uint32_t, 0x5da29c), hwnd, &pt);

                        if (FIELD(uint8_t, self, 0x230) != 0) {
                            pt.y += FIELD(uint32_t, self, 0x1b8);
                        }

                        uint32_t endY =
                            (FIELD(uint32_t, entries, off + 0x0c) -
                             FIELD(uint32_t, entries, off + 0x04)) + pt.y;
                        uint32_t endX =
                            (FIELD(uint32_t, entries, off + 0x08) -
                             FIELD(uint32_t, entries, off + 0x00)) + pt.x;

                        CALL(sub_4a6fd0, sub, pt.x, pt.y, endX, endY);

                        off += 0x10;
                        --count;
                    }
                }

                CALL(RegionList_Process, sub);

                uint8_t *vtbl = (uint8_t *)FIELD(uint32_t, self, 0);
                CALL_THIS(FIELD(uint32_t, vtbl, 8), self, sub, 1);

                CALL(sub_54a2d0, ctx.begin);
            }
        }
        else if (msg == 0x14) {
            return FIELD(uint8_t, self, 0x1e) == 0 ? 1u : 0u;
        }
    }
    else if (msg == 0x211) {
        FIELD(uint8_t, self, 0x230) = (uint8_t)CALL(sub_4a8d40, self);
    }
    else if (msg == 0x311) {
        CALL(BuildNearestPaletteTable_547020);
    }

    return 0;
}
