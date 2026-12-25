#include "../decomp.h"

/* arithmetic shift right by 8, written without relying on >> of a negative value */
static int32_t Sar8(int32_t v) {
    if (v >= 0) {
        return (int32_t)((uint32_t)v >> 8);
    }
    return (int32_t)~((uint32_t)(~v) >> 8);
}

/* draws a scaled patterned block through virtual surface methods */
GAME_FN(0x558c20, CDECLCALL, uint32_t, Wipe_Scatter, (void *dstObj, void *srcObj, int32_t originX, int32_t originY, int32_t scaleAmt, uint32_t mode, uint32_t extra, uint32_t last)) {
    if (scaleAmt <= 0) {
        return 0;
    }

    /* with a plain scale and a known mode one call does the whole block */
    if (scaleAmt >= 0x100 && mode <= 3) {
        void *vtable = (void *)(uintptr_t)FIELD(uint32_t, dstObj, 0);
        switch (mode) {
        case 0:
            return CALL_THIS(FIELD(uint32_t, vtable, 0x0c), dstObj, srcObj, originX, originY, 0, 0, last);
        case 1:
            return CALL_THIS(FIELD(uint32_t, vtable, 0x08), dstObj, srcObj, originX, originY, 0, 0, last);
        case 2:
            return CALL_THIS(FIELD(uint32_t, vtable, 0x20), dstObj, srcObj, originX, originY, extra, 0, 0, last);
        case 3:
            return CALL_THIS(FIELD(uint32_t, vtable, 0x4c), dstObj, srcObj, originX, originY, 0, 0, last);
        }
    }

    uint8_t *frame = (uint8_t *)guest_frame();

    /* the source reports its width and height into the frame scratch */
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, srcObj, 0), 0x38),
              srcObj, (void *)(frame + 0x10), (void *)(frame + 0x08));

    CALL(Wipe_EnsureTables);

    int32_t width = FIELD(int32_t, frame, 0x10);
    int32_t height = FIELD(int32_t, frame, 0x08);
    int32_t span = (int32_t)((uint32_t)width + (uint32_t)height);
    int32_t scale = span - Sar8((int32_t)((uint32_t)span * (uint32_t)scaleAmt));

    for (int32_t y = 0; y < height; y += 2) {
        for (int32_t x = 0; x < width; x += 4) {
            FIELD(int32_t, frame, 0x0c) = 4;
            FIELD(int32_t, frame, 0x14) = 2;
            FIELD(int32_t, frame, 0x3c) = x;
            FIELD(int32_t, frame, 0x04) = y;

            int32_t tileX = x;
            int32_t tileY = y;
            if (tileX < 0) {
                tileX = 0;
                FIELD(int32_t, frame, 0x3c) = 0;
            }
            if (tileY < 0) {
                tileY = 0;
                FIELD(int32_t, frame, 0x04) = 0;
            }

            if (tileX + 4 > width) {
                FIELD(int32_t, frame, 0x0c) = width - tileX;
            }

            int32_t tileHeight = (tileY + 2 > height) ? height - tileY : FIELD(int32_t, frame, 0x14);
            int32_t right = FIELD(int32_t, frame, 0x0c) + tileX;
            int32_t bottom = tileHeight + tileY;

            WIN32(SetRect, (void *)(frame + 0x18), tileX, tileY, right, bottom);

            if (mode <= 3) {
                void *vtable = (void *)(uintptr_t)FIELD(uint32_t, dstObj, 0);
                uint8_t *noise = (uint8_t *)(uintptr_t)Wipe_Noise;
                uint32_t noisePos = (uint32_t)x + (uint32_t)y;

                int32_t drawY = (int32_t)((uint32_t)Sar8((int32_t)((uint32_t)noise[(noisePos + 1) & 0xff] * (uint32_t)scale)) +
                                          (uint32_t)tileY + (uint32_t)originY);
                int32_t drawX = (int32_t)((uint32_t)Sar8((int32_t)((uint32_t)noise[noisePos & 0xff] * (uint32_t)scale)) +
                                          (uint32_t)tileX + (uint32_t)originX);

                switch (mode) {
                case 0:
                    CALL_THIS(FIELD(uint32_t, vtable, 0x0c), dstObj, srcObj, drawX, drawY,
                              (void *)(frame + 0x18), 0, last);
                    break;
                case 1:
                    CALL_THIS(FIELD(uint32_t, vtable, 0x08), dstObj, srcObj, drawX, drawY,
                              (void *)(frame + 0x18), 0, last);
                    break;
                case 2:
                    CALL_THIS(FIELD(uint32_t, vtable, 0x20), dstObj, srcObj, drawX, drawY,
                              extra, (void *)(frame + 0x18), 0, last);
                    break;
                case 3:
                    CALL_THIS(FIELD(uint32_t, vtable, 0x4c), dstObj, srcObj, drawX, drawY,
                              (void *)(frame + 0x18), 0, last);
                    break;
                }
            }
        }
    }

    return 0;
}
