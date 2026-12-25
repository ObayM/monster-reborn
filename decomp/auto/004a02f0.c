#include "../decomp.h"

static uint32_t asr1_4a02f0(uint32_t x) {
    return (x >> 1) | (x & 0x80000000u);
}

static uint32_t asr16_4a02f0(uint32_t x) {
    return (x >> 16) | ((x & 0x80000000u) ? 0xffff0000u : 0u);
}

/* Computes scaled and rotated rectangle corners, then passes them to a virtual method. */
GAME_FN(0x4a02f0, THISCALL, uint32_t, sub_4a02f0, (uint32_t self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8)) {
    uint8_t *fr = (uint8_t *)guest_frame();
    uint32_t rectOrNull = FIELD(uint32_t, fr, 0x44);
    uint32_t targetObj;
    uint32_t widthVal;

    FIELD(uint32_t, fr, 0x18) = self;
    targetObj = FIELD(uint32_t, fr, 0x40);

    if (rectOrNull == 0) {
        uint32_t vtbl = FIELD(uint32_t, (void *)(uintptr_t)targetObj, 0);
        uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x38);
        CALL_THIS(fn, targetObj, (void *)(fr + 0x10), (void *)(fr + 0x14));
        widthVal = FIELD(uint32_t, fr, 0x10);
    } else {
        uint32_t r2 = FIELD(uint32_t, (void *)(uintptr_t)rectOrNull, 0x08);
        uint32_t r0 = FIELD(uint32_t, (void *)(uintptr_t)rectOrNull, 0x00);
        uint32_t r3 = FIELD(uint32_t, (void *)(uintptr_t)rectOrNull, 0x0c);
        uint32_t r1 = FIELD(uint32_t, (void *)(uintptr_t)rectOrNull, 0x04);
        uint32_t heightVal = r3 - r1;
        widthVal = r2 - r0;
        FIELD(uint32_t, fr, 0x10) = widthVal;
        FIELD(uint32_t, fr, 0x14) = heightVal;
    }

    {
        uint32_t scale = FIELD(uint32_t, fr, 0x54);
        uint32_t scaledW = CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), widthVal, scale, 0x10000);
        uint32_t heightIn = FIELD(uint32_t, fr, 0x14);
        uint32_t scaledH = CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), heightIn, scale, 0x10000);
        uint32_t mode = FIELD(uint32_t, fr, 0x58);
        uint32_t xoff;
        uint32_t yoff;

        switch (mode) {
        case 0:
            xoff = 0;
            yoff = 0;
            break;
        case 1:
            xoff = scaledW;
            yoff = 0;
            break;
        case 2:
            xoff = 0;
            yoff = scaledH;
            break;
        case 3:
            xoff = scaledW;
            yoff = scaledH;
            break;
        case 4:
            xoff = asr1_4a02f0(scaledW);
            yoff = asr1_4a02f0(scaledH);
            break;
        default:
            xoff = FIELD(uint32_t, fr, 0x44);
            yoff = FIELD(uint32_t, fr, 0x44);
            break;
        }

        {
            uint32_t baseY = FIELD(uint32_t, fr, 0x4c);
            uint32_t baseX = FIELD(uint32_t, fr, 0x48);
            uint32_t y2 = scaledH + baseY;
            uint32_t centerX = xoff + baseX;
            uint32_t x2;
            uint32_t centerY;
            uint8_t initFlag;

            FIELD(uint32_t, fr, 0x1c) = baseX;
            x2 = scaledW + baseX;
            FIELD(uint32_t, fr, 0x2c) = baseX;

            initFlag = GAME_VAR(uint8_t, 0x5f3533);
            FIELD(uint32_t, fr, 0x30) = y2;
            FIELD(uint32_t, fr, 0x38) = y2;
            centerY = yoff + baseY;
            FIELD(uint32_t, fr, 0x20) = baseY;
            FIELD(uint32_t, fr, 0x24) = x2;
            FIELD(uint32_t, fr, 0x28) = baseY;
            FIELD(uint32_t, fr, 0x34) = x2;

            if ((initFlag & 1u) == 0) {
                GAME_VAR(uint8_t, 0x5f3533) = (uint8_t)(initFlag | 1u);
                CALL(Cosines_Init, 0x5f3532);
                CALL(sub_5c387c, AT_Nothing_4a04b0);
            }

            {
                uint32_t angle = FIELD(uint32_t, fr, 0x50);
                uint32_t idx1;
                uint32_t idx2;
                uint32_t t1;
                uint32_t t2;

                FIELD(uint32_t, fr, 0x58) = 4;
                angle = 0u - angle;
                idx1 = (angle - 0x80u) & 0x1ffu;
                idx2 = angle & 0x1ffu;
                t1 = ((uint32_t *)&GAME_VAR(uint32_t, 0xa52ee8))[idx1];
                t2 = ((uint32_t *)&GAME_VAR(uint32_t, 0xa52ee8))[idx2];
                FIELD(uint32_t, fr, 0x48) = t1;
                FIELD(uint32_t, fr, 0x54) = t2;

                {
                    uint32_t *p = (uint32_t *)(fr + 0x20);
                    uint32_t sinCur = FIELD(uint32_t, fr, 0x48);

                    for (;;) {
                        uint32_t dx = p[-1];
                        uint32_t dy = p[0];
                        uint32_t cosv = FIELD(uint32_t, fr, 0x54);
                        uint32_t rx;
                        uint32_t sinv;
                        uint32_t ry;
                        uint32_t cnt;

                        dx -= centerX;
                        dy -= centerY;

                        rx = cosv * dx - sinCur * dy;
                        sinv = FIELD(uint32_t, fr, 0x48);
                        rx = asr16_4a02f0(rx);
                        rx += centerX;
                        p[-1] = rx;

                        ry = cosv * dy;
                        p += 2;
                        ry += sinv * dx;
                        cnt = FIELD(uint32_t, fr, 0x58);
                        ry = asr16_4a02f0(ry);
                        ry += centerY;
                        cnt--;
                        p[-2] = ry;
                        FIELD(uint32_t, fr, 0x58) = cnt;
                        sinCur = sinv;
                        if (cnt == 0) {
                            break;
                        }
                    }
                }

                {
                    uint32_t finalArg8 = FIELD(uint32_t, fr, 0x5c);
                    uint32_t savedThis = FIELD(uint32_t, fr, 0x18);
                    uint32_t vtbl = FIELD(uint32_t, (void *)(uintptr_t)savedThis, 0);
                    uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0xa0);
                    uint32_t finalArg2 = FIELD(uint32_t, fr, 0x44);
                    uint32_t finalArg1 = FIELD(uint32_t, fr, 0x40);

                    return CALL_THIS(fn, savedThis, finalArg1, finalArg2, (void *)(fr + 0x1c), finalArg8);
                }
            }
        }
    }
}
