#include "../types/canvas.h"

/* averages two pixels per channel, with the carry trick the blitters share */
static uint32_t AveragePixel_49ae80(uint32_t src, uint32_t dst)
{
    uint32_t t = ((src & dst) << 1) + ((src ^ dst) & 0xfefefefe);
    t = (((t & 0x01010100) >> 8) + 0x7f7f7f) ^ 0x7f7f7f;
    return (src + dst - t) | t;
}

/* add-blends the source onto the destination, reading the source rows right to left */
GAME_FN(0x49ae80, THISCALL, uint32_t, Canvas_FlipAdd,
        (uint8_t *self, uint8_t *arg1, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6))
{
    Canvas *dst = (Canvas *)self;
    Canvas *src = ((CanvasRef *)arg1)->canvas;

    if (CALL(Canvas_ClipFlipBlit, dst, arg1, arg2, arg3, arg4, arg5, arg6) != 0)
        return 0;

    uint32_t rows = dst->dst_bottom - dst->dst_top;
    uint32_t cols = dst->dst_right - dst->dst_left;

    uint32_t dstRowDelta = dst->pitch - (cols << 2);
    uint32_t srcPitch = src->pitch;

    uint32_t dp = (uint32_t)dst->pixels + dst->pitch * dst->dst_top + dst->dst_left * 4u;
    uint32_t sp = (uint32_t)src->pixels + dst->src_top * srcPitch + dst->src_right * 4u;

    if (dst->unscaled == 1) {
        uint32_t src_left = dst->src_left;
        uint32_t src_right = dst->src_right;
        uint32_t srcRowDelta = srcPitch + (((src_left << 30) - src_left + src_right) * 4u);

        uint32_t rowsLeft = rows;
        do {
            uint32_t colsLeft = cols;
            do {
                sp -= 4u;
                uint32_t s = *(uint32_t *)sp;
                uint32_t d = *(uint32_t *)dp;
                *(uint32_t *)dp = AveragePixel_49ae80(s, d);
                dp += 4u;
            } while (--colsLeft != 0);

            dp += dstRowDelta;
            sp += srcRowDelta;
        } while (--rowsLeft != 0);

        return 0;
    }

    uint32_t srcStep = (0u - (uint32_t)dst->x_step) << 2;
    uint32_t srcRowAdvance = dst->y_step * srcPitch;

    uint32_t xInit = dst->x_error;
    uint32_t xAdd  = dst->x_add;
    uint32_t xWrap = dst->x_wrap;
    uint32_t yAcc  = dst->y_error;
    uint32_t yAdd  = dst->y_add;
    uint32_t yWrap = dst->y_wrap;

    uint32_t rowsLeft = rows;
    do {
        uint32_t rowStart = sp;
        uint32_t xAcc = xInit;
        uint32_t colsLeft = cols;

        do {
            uint32_t s = *(uint32_t *)(sp - 4u);
            uint32_t d = *(uint32_t *)dp;
            *(uint32_t *)dp = AveragePixel_49ae80(s, d);
            dp += 4u;

            sp += srcStep;

            uint32_t prevX = xAcc;
            xAcc += xAdd;
            if (xAcc < prevX) {
                sp -= 4u;
                xAcc -= xWrap;
            }
        } while (--colsLeft != 0);

        dp += dstRowDelta;
        sp = rowStart + srcRowAdvance;

        uint32_t prevY = yAcc;
        yAcc += yAdd;
        if (yAcc < prevY) {
            sp += srcPitch;
            yAcc -= yWrap;
        }
    } while (--rowsLeft != 0);

    return 0;
}
