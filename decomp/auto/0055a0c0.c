#include "../decomp.h"

static uint32_t sar32_55a0c0(uint32_t v, unsigned n) {
    n &= 31u;
    uint32_t r = v >> n;
    if (v & 0x80000000u) {
        r |= ~(0xFFFFFFFFu >> n);
    }
    return r;
}

/* Tiles a transformed rendering primitive, or directly forwards one primitive when scaled fully. */
GAME_FN(0x55a0c0, CDECLCALL, uint32_t, DrawTiledTransformed_55a0c0,
        (uint32_t obj, uint32_t boundsObj, uint32_t xArg, uint32_t yArg,
         uint32_t scale, uint32_t mode, uint32_t extra, uint32_t flag))
{
    uint8_t *frame = (uint8_t *)guest_frame();

    if ((int32_t)scale <= 0) {
        return 0;
    }

    if ((int32_t)scale >= 0x100 && mode <= 3u) {
        uint32_t vt = *(uint32_t *)obj;
        if (mode == 0) {
            return CALL_THIS(((uint32_t *)vt)[3], obj, boundsObj, xArg, yArg, 0u, 0u, flag);
        }
        if (mode == 1) {
            return CALL_THIS(((uint32_t *)vt)[2], obj, boundsObj, xArg, yArg, 0u, 0u, flag);
        }
        if (mode == 2) {
            return CALL_THIS(((uint32_t *)vt)[8], obj, boundsObj, xArg, yArg, extra, 0u, 0u, flag);
        }
        return CALL_THIS(((uint32_t *)vt)[19], obj, boundsObj, xArg, yArg, 0u, 0u, flag);
    }

    {
        uint32_t boundsVt = *(uint32_t *)boundsObj;
        CALL_THIS(((uint32_t *)boundsVt)[14], boundsObj,
                  (uint32_t)(frame + 0x14), (uint32_t)(frame + 0x04));
        CALL_CDECL(0x558bc0);

        uint32_t width = *(uint32_t *)(frame + 0x14);
        uint32_t height = *(uint32_t *)(frame + 0x04);

        *(uint32_t *)(frame + 0x0c) = 0u;

        uint32_t sum = width + height;
        uint32_t nNumber = sum - sar32_55a0c0(sum * scale, 8);
        *(uint32_t *)(frame + 0x48) = nNumber;

        uint32_t phase = (0x100u - scale) << 1;
        *(uint32_t *)(frame + 0x20) = phase;

        if ((int32_t)height <= 0) {
            return 0;
        }

        {
            uint32_t y = 0;
            while ((int32_t)y < (int32_t)height) {
                *(uint32_t *)(frame + 0x08) = 0u;

                if ((int32_t)width > 0) {
                    uint32_t ph = *(uint32_t *)(frame + 0x20);
                    uint32_t idxA = sar32_55a0c0(ph, 2) & 0x1ffu;
                    uint32_t idxB = (ph + 0xffffff80u) & 0x1ffu;

                    *(uint32_t *)(frame + 0x18) = 0xa52ee8u + idxA * 4u;
                    *(uint32_t *)(frame + 0x1c) = 0xa52ee8u + idxB * 4u;

                    {
                        uint32_t x = 0;
                        while ((int32_t)x < (int32_t)width) {
                            uint32_t ptrA = *(uint32_t *)(frame + 0x18);
                            uint32_t ptrB = *(uint32_t *)(frame + 0x1c);
                            uint32_t tabX = *(const uint32_t *)ptrA;
                            uint32_t tabY = *(const uint32_t *)ptrB;

                            int32_t halfW = (int32_t)width / 2;
                            uint32_t dx = x - (uint32_t)halfW;
                            uint32_t prodX = dx * tabX;

                            int32_t halfH = (int32_t)height / 2;
                            uint32_t dy = y - (uint32_t)halfH;
                            uint32_t prodY = dy * tabY;

                            uint32_t xc = x;
                            if ((int32_t)xc < 0) {
                                xc = 0u;
                            }
                            uint32_t yc = y;
                            if ((int32_t)yc < 0) {
                                yc = 0u;
                            }

                            *(uint32_t *)(frame + 0x10) = 4u;
                            if ((int32_t)(xc + 4u) > (int32_t)width) {
                                *(uint32_t *)(frame + 0x10) = width - xc;
                            }

                            uint32_t rectHeight = 2u;
                            if ((int32_t)(yc + 2u) > (int32_t)height) {
                                rectHeight = height - yc;
                            }

                            uint32_t left = xc;
                            uint32_t top = yc;
                            uint32_t right = left + *(uint32_t *)(frame + 0x10);
                            uint32_t bottom = top + rectHeight;

                            CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
                                     (uint32_t)(frame + 0x24),
                                     left, top, right, bottom);

                            if (mode <= 3u) {
                                uint32_t vt = *(uint32_t *)obj;
                                *(uint32_t *)(frame + 0x10) = vt;

                                uint32_t nNum = *(uint32_t *)(frame + 0x48);
                                uint32_t mulY = CALL_STD(GAME_VAR(uint32_t, 0x5da1e0),
                                                         nNum, prodY, 0x1000000u);
                                uint32_t drawY = mulY + yc + yArg;

                                uint32_t mulX = CALL_STD(GAME_VAR(uint32_t, 0x5da1e0),
                                                         nNum, prodX, 0x1000000u);
                                uint32_t drawX = mulX + xc + xArg;
                                uint32_t rectPtr = (uint32_t)(frame + 0x24);

                                if (mode == 0) {
                                    CALL_THIS(((uint32_t *)vt)[3], obj, boundsObj,
                                              drawX, drawY, rectPtr, 0u, flag);
                                } else if (mode == 1) {
                                    CALL_THIS(((uint32_t *)vt)[2], obj, boundsObj,
                                              drawX, drawY, rectPtr, 0u, flag);
                                } else if (mode == 2) {
                                    CALL_THIS(((uint32_t *)vt)[8], obj, boundsObj,
                                              drawX, drawY, extra, rectPtr, 0u, flag);
                                } else {
                                    CALL_THIS(((uint32_t *)vt)[19], obj, boundsObj,
                                              drawX, drawY, rectPtr, 0u, flag);
                                }
                            }

                            x += 4u;
                            *(uint32_t *)(frame + 0x08) = x;
                        }
                    }
                }

                y += 2u;
                *(uint32_t *)(frame + 0x0c) = y;
            }
        }
    }

    return 0;
}
