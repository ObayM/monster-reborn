#include "../decomp.h"

/* destination rectangle for one strip, the way the drawing methods take it */
typedef struct TileRect {
    int32_t left;   /* 0x00 */
    int32_t top;    /* 0x04 */
    int32_t right;  /* 0x08 */
    int32_t bottom; /* 0x0c */
} TileRect;
_Static_assert(offsetof(TileRect, left) == 0x0 && offsetof(TileRect, top) == 0x4 &&
               offsetof(TileRect, right) == 0x8 && offsetof(TileRect, bottom) == 0xc, "TileRect");

/* the original function's stack frame, so the slots stay at their original offsets */
typedef struct WipeFrame {
    uint8_t unused[8];  /* 0x00 */
    int32_t count;      /* 0x08 */
    int32_t remaining;  /* 0x0c */
    int32_t height;     /* 0x10 */
    int32_t step;       /* 0x14 */
    int32_t stripCount; /* 0x18 */
    TileRect rect;      /* 0x1c */
    uint8_t unused2[4]; /* 0x2c */
    int32_t arg[10];    /* 0x30 copies of the ten arguments */
} WipeFrame;
_Static_assert(offsetof(WipeFrame, count) == 0x08 && offsetof(WipeFrame, remaining) == 0x0c &&
               offsetof(WipeFrame, height) == 0x10 && offsetof(WipeFrame, step) == 0x14 &&
               offsetof(WipeFrame, stripCount) == 0x18 && offsetof(WipeFrame, rect) == 0x1c &&
               offsetof(WipeFrame, arg) == 0x30, "WipeFrame");

/* x / 256, truncating toward zero the way a signed division rounds */
static int32_t Div256(uint32_t x) {
    if (x & 0x80000000u) x += 0xffu;
    return (int32_t)((x >> 8) | ((x & 0x80000000u) ? 0xff000000u : 0u));
}

/* Strips of columns open one after another. */
GAME_FN(0x558600, CDECLCALL, uint32_t, Wipe_ColumnStripsRun,
        (uint32_t dst, uint32_t src, uint32_t srcX, uint32_t srcY, int32_t progress,
         uint32_t toRight, int32_t mode, uint32_t modeArg, int32_t stripWidth, uint32_t param)) {
    if (progress <= 0) {
        return 0;
    }

    /* already done: draw the whole source once, with no strip rectangle */
    if (progress >= 0x100 && (uint32_t)mode <= 3) {
        uint32_t vtbl = *(uint32_t *)src;
        switch ((uint32_t)mode) {
        case 0:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x0c), src, dst, srcX, srcY, 0u, 0u, param);
        case 1:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x08), src, dst, srcX, srcY, 0u, 0u, param);
        case 2:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x20), src, dst, srcX, srcY, modeArg, 0u, 0u, param);
        case 3:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x4c), src, dst, srcX, srcY, 0u, 0u, param);
        }
    }

    WipeFrame *frame = (WipeFrame *)guest_frame();
    frame->arg[0] = (int32_t)dst;
    frame->arg[1] = (int32_t)src;
    frame->arg[2] = (int32_t)srcX;
    frame->arg[3] = (int32_t)srcY;
    frame->arg[4] = progress;
    frame->arg[5] = (int32_t)toRight;
    frame->arg[6] = mode;
    frame->arg[7] = (int32_t)modeArg;
    frame->arg[8] = stripWidth;
    frame->arg[9] = (int32_t)param;
    frame->height = 0;

    CALL_THIS(*(uint32_t *)(*(uint32_t *)dst + 0x38), dst, frame->arg, &frame->height);

    int32_t width = frame->arg[0];
    stripWidth = frame->arg[8];
    int32_t height = frame->height;

    frame->rect.top = 0;
    frame->count = 0;

    int32_t stripCount = (int32_t)((uint32_t)width + (uint32_t)stripWidth + 1u) / stripWidth;
    frame->stripCount = stripCount;

    int32_t step = Div256(((uint32_t)stripCount + (uint32_t)stripWidth) * (uint32_t)progress);
    frame->step = step;
    frame->rect.bottom = height;

    if (stripCount <= 0) {
        return 0;
    }

    src = (uint32_t)frame->arg[1];
    srcY = (uint32_t)frame->arg[3];
    param = (uint32_t)frame->arg[9];
    frame->arg[4] = 0;
    frame->remaining = step;

    for (;;) {
        if (frame->count >= step) {
            return 0;
        }

        int32_t chunk = frame->remaining;
        if (chunk > stripWidth) {
            chunk = stripWidth;
        }

        int32_t offset = frame->arg[4];
        frame->rect.left = offset;

        int32_t left;
        int32_t right;
        if ((frame->arg[5] & 0xffu) != 0) {
            right = (int32_t)((uint32_t)offset + (uint32_t)chunk);
            frame->rect.right = right;
            left = offset;
        } else {
            right = (int32_t)((uint32_t)width - (uint32_t)offset);
            frame->rect.right = right;
            left = (int32_t)((uint32_t)right - (uint32_t)chunk);
            frame->rect.left = left;
        }

        if (right > width) {
            right = (int32_t)((uint32_t)width - 1u);
            frame->rect.right = right;
        }
        if (left < 0) {
            left = 0;
            frame->rect.left = left;
        }

        mode = frame->arg[6];
        if ((uint32_t)mode <= 3) {
            uint32_t drawX = (uint32_t)left + (uint32_t)frame->arg[2];
            uint32_t vtbl = *(uint32_t *)src;
            switch ((uint32_t)mode) {
            case 0:
                CALL_THIS(*(uint32_t *)(vtbl + 0x0c), src, dst, drawX, srcY, &frame->rect, 0u, param);
                break;
            case 1:
                CALL_THIS(*(uint32_t *)(vtbl + 0x08), src, dst, drawX, srcY, &frame->rect, 0u, param);
                break;
            case 2:
                CALL_THIS(*(uint32_t *)(vtbl + 0x20), src, dst, drawX, srcY,
                          (uint32_t)frame->arg[7], &frame->rect, 0u, param);
                break;
            case 3:
                CALL_THIS(*(uint32_t *)(vtbl + 0x4c), src, dst, drawX, srcY, &frame->rect, 0u, param);
                break;
            }
        }

        frame->count++;
        frame->remaining--;
        frame->arg[4] += stripWidth;

        if (frame->count >= stripCount) {
            return 0;
        }
    }
}
