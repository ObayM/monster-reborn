#include "../types/std.h"

/* advances the smear-columns wipe by one step, drawing through the two objects' virtual methods */
GAME_FN(0x557fe0, CDECLCALL, uint32_t, Wipe_SmearColumnsRun, (uint32_t srcObj, uint32_t dstObj, uint32_t xPos,
                                                   uint32_t yPos, int32_t step, uint32_t flags,
                                                   uint32_t mode, uint32_t mode2Arg, uint32_t color))
{
    if (step <= 0) {
        return 0;
    }

    /* a full step goes out as a single draw on the destination object */
    if (step >= 0x100 && mode <= 3) {
        switch (mode) {
        case 0:
            return VCALL(dstObj, 0x0c, srcObj, xPos, yPos, 0u, 0u, color);
        case 1:
            return VCALL(dstObj, 0x08, srcObj, xPos, yPos, 0u, 0u, color);
        case 2:
            return VCALL(dstObj, 0x20, srcObj, xPos, yPos, mode2Arg, 0u, 0u, color);
        case 3:
            return VCALL(dstObj, 0x4c, srcObj, xPos, yPos, 0u, 0u, color);
        }
    }

    uint8_t *frame = (uint8_t *)guest_frame();

    /* the two query calls write their results back into the frame slots they are passed */
    uint32_t src = *(volatile uint32_t *)(frame + 0x28);
    VCALL(src, 0x38, frame + 0x28, frame + 0x38);

    uint32_t dst = *(volatile uint32_t *)(frame + 0x2c);
    VCALL(dst, 0x38, frame + 0x04, frame + 0x08);

    uint32_t srcHeight = *(volatile uint32_t *)(frame + 0x38);
    uint32_t srcWidth = *(volatile uint32_t *)(frame + 0x28);

    *(volatile uint32_t *)(frame + 0x10) = srcHeight;
    *(volatile uint32_t *)(frame + 0x20) = srcHeight;
    *(volatile uint32_t *)(frame + 0x18) = 0;

    int32_t columns = (int32_t)((uint32_t)srcWidth * (uint32_t)step) / 256;

    uint32_t srcLeft;
    if (*(volatile uint8_t *)(frame + 0x3c) != 0) {
        *(volatile uint32_t *)(frame + 0x1c) = srcWidth;
        srcLeft = srcWidth - (uint32_t)columns;
        *(volatile uint32_t *)(frame + 0x14) = srcLeft;
    } else {
        *(volatile uint32_t *)(frame + 0x1c) = (uint32_t)columns;
        srcLeft = 0;
        *(volatile uint32_t *)(frame + 0x14) = 0;
    }

    uint32_t srcRight = *(volatile uint32_t *)(frame + 0x1c);
    uint32_t colorArg = *(volatile uint32_t *)(frame + 0x48);
    uint32_t baseX = *(volatile uint32_t *)(frame + 0x30);

    /* draw the columns this step reveals */
    if (srcLeft != srcRight) {
        uint32_t drawMode = *(volatile uint32_t *)(frame + 0x40);
        if (drawMode <= 3) {
            uint32_t yPosNow = *(volatile uint32_t *)(frame + 0x34);
            uint32_t drawX = srcLeft + baseX;
            switch (drawMode) {
            case 0:
                VCALL(dst, 0x0c, src, drawX, yPosNow, frame + 0x14, 0u, colorArg);
                break;
            case 1:
                VCALL(dst, 0x08, src, drawX, yPosNow, frame + 0x14, 0u, colorArg);
                break;
            case 2: {
                uint32_t extra = *(volatile uint32_t *)(frame + 0x44);
                VCALL(dst, 0x20, src, drawX, yPosNow, extra, frame + 0x14, 0u, colorArg);
                break;
            }
            case 3:
                VCALL(dst, 0x4c, src, drawX, yPosNow, frame + 0x14, 0u, colorArg);
                break;
            }
        }
    }

    /* then draw the smear column ahead of it */
    uint32_t oldLeft = *(volatile uint32_t *)(frame + 0x14);
    uint32_t drawX;
    uint32_t dstX;
    uint32_t newLeft;
    if (*(volatile uint8_t *)(frame + 0x3c) != 0) {
        drawX = 0;
        *(volatile uint32_t *)(frame + 0x1c) = oldLeft;
        dstX = oldLeft + baseX;
        newLeft = oldLeft - 1;
        *(volatile uint32_t *)(frame + 0x14) = newLeft;
    } else {
        uint32_t right = *(volatile uint32_t *)(frame + 0x1c);
        drawX = right + baseX;
        *(volatile uint32_t *)(frame + 0x1c) = right + 1;
        uint32_t dstLength = *(volatile uint32_t *)(frame + 0x04);
        uint32_t value = dstLength - right;
        *(volatile uint32_t *)(frame + 0x14) = right;
        value -= baseX;
        dstX = value;
        newLeft = right;
    }

    *(volatile uint32_t *)(frame + 0x0c) = dstX;
    if ((int32_t)newLeft < 0) {
        *(volatile uint32_t *)(frame + 0x14) = 0;
    }

    uint32_t widthNow = *(volatile uint32_t *)(frame + 0x28);
    uint32_t rightNow = *(volatile uint32_t *)(frame + 0x1c);
    if ((int32_t)rightNow > (int32_t)widthNow) {
        *(volatile uint32_t *)(frame + 0x1c) = widthNow;
    }

    uint32_t finalMode = *(volatile uint32_t *)(frame + 0x40);
    if (finalMode <= 3) {
        uint32_t yPosNow = *(volatile uint32_t *)(frame + 0x34);
        switch (finalMode) {
        case 0:
            VCALL(dst, 0x0c, src, drawX, yPosNow, frame + 0x14, frame + 0x0c, colorArg);
            break;
        case 1:
            VCALL(dst, 0x08, src, drawX, yPosNow, frame + 0x14, frame + 0x0c, colorArg);
            break;
        case 2: {
            uint32_t extra = *(volatile uint32_t *)(frame + 0x44);
            VCALL(dst, 0x20, src, drawX, yPosNow, extra, frame + 0x14, frame + 0x0c, colorArg);
            break;
        }
        case 3:
            VCALL(dst, 0x4c, src, drawX, yPosNow, frame + 0x14, frame + 0x0c, colorArg);
            break;
        }
    }

    return 0;
}
