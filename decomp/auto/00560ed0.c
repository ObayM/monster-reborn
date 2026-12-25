#include "../decomp.h"

/* Redraw/refresh routine: resolves a size, builds an image surface and copies it rotated into this+0xc; returns 0 ok, 1/2 failure */
static uint32_t vslot_560ed0(uint8_t *obj, uint32_t off) {
    return FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, obj, 0), off);
}

GAME_FN(0x560ed0, THISCALL, uint32_t, TextImage_Draw, (uint8_t *self)) {
    uint8_t *sub = self + 0xc;
    uint32_t wa, hb, w2, h2;
    uint32_t strA[4];
    uint32_t strB[4];
    uint32_t objC[4];
    uint32_t esi;

    if (FIELD(uint8_t, self, 0x60) == 0) {
        if ((uint8_t)CALL(Canvas_IsLoaded, FIELD(uint32_t, self, 8)) == 0) {
            CALL(Font_Measure, sub, &wa, &hb);
            if (wa == 0 || hb == 0) {
                hb = 1;
                wa = 1;
            }
            if (CALL_THIS(vslot_560ed0(self, 0x68), self, wa, hb, 0) != 0)
                return 1;
        }
        {
            uint32_t r = CALL(Canvas_GetDC, FIELD(uint32_t, self, 8));
            CALL(Font_DrawText, sub, r, FIELD(uint32_t, self, 0x58), FIELD(uint32_t, self, 0x5c));
        }
        {
            uint8_t *o = (uint8_t *)FIELD(uint32_t, self, 8);
            uint8_t *p = (uint8_t *)CALL_THIS(vslot_560ed0(o, 0x90), o);
            *p = 0;
        }
        return 0;
    }

    {
        const uint8_t *src = (const uint8_t *)FIELD(uint32_t, self, 0x38);
        uint32_t len = 0;
        int convert = 1;
        if (src == NULL)
            src = (const uint8_t *)ADDR(String_Empty);
        strA[0] = 0;
        CALL(String_Tidy, strA, 0);
        while (src[len] != 0)
            len++;
        if ((uint8_t)CALL(String_Reserve, strA, len, 1) != 0) {
            uint8_t *dst = (uint8_t *)strA[1];
            uint32_t i;
            for (i = 0; i < len; i++)
                dst[i] = src[i];
            CALL(String_SetLength, strA, len);
        }
        if (strA[2] != 0) {
            const uint8_t *p = (const uint8_t *)strA[1];
            if (p == NULL)
                p = (const uint8_t *)ADDR(String_Empty);
            if (*p == 0x40)
                convert = 0;
        }
        if (convert) {
            uint32_t r = CALL(String_Prepend, strB, 0x40, strA);
            uint8_t *ptr;
            CALL(Font_SetFace, sub, r);
            ptr = (uint8_t *)strB[1];
            if (ptr != NULL) {
                uint8_t c = *(ptr - 1);
                if (c == 0 || c == 0xff)
                    CALL(Mem_Free, ptr - 1);
                else
                    *(ptr - 1) = (uint8_t)(c - 1);
            }
        }
    }

    if ((uint8_t)CALL(Canvas_IsLoaded, FIELD(uint32_t, self, 8)) == 0) {
        CALL(Font_Measure, sub, &wa, &hb);
        if (wa == 0 || hb == 0) {
            hb = 1;
            wa = 1;
        }
        if (CALL_THIS(vslot_560ed0(self, 0x68), self, hb, wa, 0) != 0) {
            esi = 1;
            goto done;
        }
    } else {
        CALL_THIS(vslot_560ed0(self, 0x38), self, &wa, &hb);
    }

    {
        uint32_t savedEdi = FIELD(uint32_t, self, 0x50);
        uint32_t savedEbx = FIELD(uint32_t, self, 0x54);
        CALL(Font_SetOffset, sub, savedEbx, -savedEdi);
        CALL(CanvasRef_Construct, objC);
        CALL(Canvas_SetUseDib, objC[2], 1);
        if (CALL(Holder_CreateCleared, objC, wa, hb, 0) != 0) {
            CALL(CanvasRef_Destruct, objC);
            esi = 2;
            goto done;
        }
        {
            uint32_t r = CALL(Canvas_GetDC, objC[2]);
            CALL(Font_DrawText, sub, r, FIELD(uint32_t, self, 0x58), FIELD(uint32_t, self, 0x5c));
        }
        CALL_THIS(vslot_560ed0(self, 0x38), self, &w2, &h2);
        {
            int32_t i = 0;
            if ((int32_t)hb > 0) {
                do {
                    uint32_t b0 = CALL(Canvas_GetPixels, FIELD(uint32_t, self, 8));
                    uint32_t *d = (uint32_t *)(b0 + (w2 - (uint32_t)i) * 4 - 4);
                    uint32_t obj = objC[2];
                    uint32_t t = CALL(Canvas_GetBounds, obj);
                    uint32_t s0 = CALL(Canvas_GetPixels, obj);
                    uint32_t *s = (uint32_t *)(s0 + FIELD(uint32_t, (uint8_t *)t, 8) * (uint32_t)i * 4);
                    int32_t j = 0;
                    if ((int32_t)wa > 0) {
                        do {
                            uint32_t v = *s;
                            s++;
                            *d = v;
                            j++;
                            d += w2;
                        } while (j < (int32_t)wa);
                    }
                    i++;
                } while (i < (int32_t)hb);
            }
        }
        CALL(Font_SetOffset, sub, savedEdi, savedEbx);
        {
            uint8_t *o = (uint8_t *)FIELD(uint32_t, self, 8);
            uint8_t *p = (uint8_t *)CALL_THIS(vslot_560ed0(o, 0x90), o);
            *p = 0;
        }
        CALL(CanvasRef_Destruct, objC);
        esi = 0;
    }

done:
    CALL(Font_SetFace, sub, strA);
    CALL(String_Tidy, strA, 1);
    return esi;
}
