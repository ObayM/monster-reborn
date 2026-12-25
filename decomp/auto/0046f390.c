#include "../decomp.h"

/* The card picture, turning over when the card changes. */
GAME_FN(0x46f390, THISCALL, void, DeckCardInfo_DrawCard, (uint32_t self, uint32_t argObj)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t pL0 = (uint32_t)(frame + 0x10);
    uint32_t pL2 = (uint32_t)(frame + 0x18);
    uint32_t pL3 = (uint32_t)(frame + 0x1c);
    uint32_t p24 = (uint32_t)(frame + 0x24);

    uint32_t state = FIELD(uint32_t, self, 0x1e8);

    if (state == 1) {
        int32_t v = (int32_t)(FIELD(uint32_t, self, 0x1e4) + 0x10u);
        FIELD(uint32_t, self, 0x1e4) = (uint32_t)v;
        if (v >= 0x100) {
            v = 0x100;
        }
        FIELD(uint32_t, self, 0x1e4) = (uint32_t)v;

        if (v > 0x80) {
            uint32_t old = FIELD(uint32_t, self, 0x1ec);
            if ((int32_t)old > 0 && old != FIELD(uint32_t, self, 0x10)) {
                uint32_t g = (uint32_t)CardArt_FullList;
                uint32_t vt = FIELD(uint32_t, g, 0);
                CALL_THIS(FIELD(uint32_t, vt, 0x0c), g, old);
            }
            FIELD(uint32_t, self, 0x1ec) = FIELD(uint32_t, self, 0x10);
        }

        if (FIELD(uint32_t, self, 0x1e4) == 0x100) {
            FIELD(uint32_t, self, 0x1e8) = 2;
        }
    } else if (state == 3) {
        int32_t raw = (int32_t)(FIELD(uint32_t, self, 0x1e4) - 0x10u);
        FIELD(uint32_t, self, 0x1e4) = (uint32_t)raw;

        int32_t v = (raw <= 0) ? 0 : raw;
        FIELD(uint32_t, self, 0x1e4) = (uint32_t)v;

        if (v < 0x80) {
            uint32_t old = FIELD(uint32_t, self, 0x1ec);
            if ((int32_t)old > 0 && old != FIELD(uint32_t, self, 0x10)) {
                uint32_t g = (uint32_t)CardArt_FullList;
                uint32_t vt = FIELD(uint32_t, g, 0);
                CALL_THIS(FIELD(uint32_t, vt, 0x0c), g, old);
            }
            FIELD(uint32_t, self, 0x1ec) = FIELD(uint32_t, self, 0x10);
        }

        if (FIELD(uint32_t, self, 0x1e4) == 0) {
            FIELD(uint32_t, self, 0x1e8) = 4;
        }
    }

    uint32_t g = (uint32_t)CardArt_FullList;

    FIELD(uint32_t, frame, 0x10) = FIELD(uint32_t, self, 0x1ec);
    uint32_t obj = FIELD(uint32_t, g, 0x50);
    uint32_t vt = FIELD(uint32_t, obj, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0), obj, pL0);

    uint32_t idx = FIELD(uint32_t, frame, 0x10);
    vt = FIELD(uint32_t, g, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0x08), g, idx, 0xffffffffu);

    uint32_t arr = FIELD(uint32_t, g, 0x28);
    idx = FIELD(uint32_t, frame, 0x10);
    FIELD(uint32_t, arr, (idx * 4u)) = 0;

    uint32_t arr60 = FIELD(uint32_t, g, 0x60);
    idx = FIELD(uint32_t, frame, 0x10);
    obj = FIELD(uint32_t, arr60, (idx * 8u + 4u));
    vt = FIELD(uint32_t, obj, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0x38), obj, pL2, pL3);

    uint32_t prog = FIELD(uint32_t, self, 0x1e4);

    if (prog == 0xffffffffu) {
        vt = FIELD(uint32_t, argObj, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0x0c), argObj, self + 0x27c, 0, 0, 0, 0, 0);
        return;
    }

    if (prog == 0 || prog == 0x100u) {
        uint32_t objA = FIELD(uint32_t, self, 0x240);
        uint32_t objE = self + 0x1f0;

        FIELD(uint32_t, frame, 0x10) = 0;
        vt = FIELD(uint32_t, objA, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0), objA, pL0);

        idx = FIELD(uint32_t, frame, 0x10);
        vt = FIELD(uint32_t, objE, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0x08), objE, idx, 0xffffffffu);

        arr = FIELD(uint32_t, objE, 0x28);
        idx = FIELD(uint32_t, frame, 0x10);
        FIELD(uint32_t, arr, (idx * 4u)) = 0;

        arr60 = FIELD(uint32_t, objE, 0x60);
        idx = FIELD(uint32_t, frame, 0x10);
        uint32_t src = FIELD(uint32_t, arr60, (idx * 8u + 4u));
        CALL(Surface_BlitConvert, self + 0x27c, src, 0, 0, 0, 0, 0);

        g = (uint32_t)CardArt_FullList;
        FIELD(uint32_t, frame, 0x10) = FIELD(uint32_t, self, 0x1ec);
        obj = FIELD(uint32_t, g, 0x50);
        vt = FIELD(uint32_t, obj, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0), obj, pL0);

        idx = FIELD(uint32_t, frame, 0x10);
        vt = FIELD(uint32_t, g, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0x08), g, idx, 0xffffffffu);

        arr = FIELD(uint32_t, g, 0x28);
        idx = FIELD(uint32_t, frame, 0x10);
        FIELD(uint32_t, arr, (idx * 4u)) = 0;

        arr60 = FIELD(uint32_t, g, 0x60);
        idx = FIELD(uint32_t, frame, 0x10);
        src = FIELD(uint32_t, arr60, (idx * 8u + 4u));
        CALL(Surface_BlitConvert, self + 0x27c, src, 7, 0x59, 0, 0, 0);

        vt = FIELD(uint32_t, argObj, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0x0c), argObj, self + 0x27c, 0, 0, 0, 0, 0);

        FIELD(uint32_t, self, 0x1e4) = 0xffffffffu;
        return;
    }

    {
        uint32_t objA = FIELD(uint32_t, self, 0x240);
        uint32_t objE = self + 0x1f0;

        FIELD(uint32_t, frame, 0x10) = 0;
        vt = FIELD(uint32_t, objA, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0), objA, pL0);

        idx = FIELD(uint32_t, frame, 0x10);
        vt = FIELD(uint32_t, objE, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0x08), objE, idx, 0xffffffffu);

        arr = FIELD(uint32_t, objE, 0x28);
        idx = FIELD(uint32_t, frame, 0x10);
        FIELD(uint32_t, arr, (idx * 4u)) = 0;

        arr60 = FIELD(uint32_t, objE, 0x60);
        idx = FIELD(uint32_t, frame, 0x10);
        uint32_t src = FIELD(uint32_t, arr60, (idx * 8u + 4u));

        vt = FIELD(uint32_t, argObj, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0x0c), argObj, src, 0, 0, 0, 0, 0);
    }

    int32_t val = (int32_t)FIELD(uint32_t, self, 0x1e4);
    g = (uint32_t)CardArt_FullList;
    uint32_t tableIdx;
    int32_t scale;

    if (val >= 0x80) {
        tableIdx = ((uint32_t)val - 0x100u) & 0x1ffu;

        FIELD(uint32_t, frame, 0x24) = FIELD(uint32_t, self, 0x1ec);
        scale = FIELD(int32_t, ADDR(Math_Cosines), (tableIdx * 4u));

        int32_t l3 = (int32_t)FIELD(uint32_t, frame, 0x1c);
        FIELD(uint32_t, frame, 0x14) = (uint32_t)l3;

        int32_t l2 = (int32_t)FIELD(uint32_t, frame, 0x18);
        int32_t prod = (int32_t)((uint32_t)scale * (uint32_t)l2);
        int32_t l0 = prod >> 16;
        FIELD(uint32_t, frame, 0x10) = (uint32_t)l0;
    } else {
        tableIdx = (0u - (uint32_t)val) & 0x1ffu;
        uint32_t slot = FIELD(uint32_t, self, 0x1ec);

        scale = FIELD(int32_t, ADDR(Math_Cosines), (tableIdx * 4u));

        int32_t l3 = (int32_t)FIELD(uint32_t, frame, 0x1c);
        FIELD(uint32_t, frame, 0x14) = (uint32_t)l3;

        int32_t l2 = (int32_t)FIELD(uint32_t, frame, 0x18);
        int32_t prod = (int32_t)((uint32_t)scale * (uint32_t)l2);
        int32_t l0 = prod >> 16;
        FIELD(uint32_t, frame, 0x10) = (uint32_t)l0;

        FIELD(uint32_t, frame, 0x24) = slot;
    }

    obj = FIELD(uint32_t, g, 0x50);
    vt = FIELD(uint32_t, obj, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0), obj, p24);

    idx = FIELD(uint32_t, frame, 0x24);
    vt = FIELD(uint32_t, g, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0x08), g, idx, 0xffffffffu);

    arr = FIELD(uint32_t, g, 0x28);
    idx = FIELD(uint32_t, frame, 0x24);
    FIELD(uint32_t, arr, (idx * 4u)) = 0;

    arr60 = FIELD(uint32_t, g, 0x60);

    {
        int32_t l0d = (int32_t)FIELD(uint32_t, frame, 0x10);
        int32_t l2d = (int32_t)FIELD(uint32_t, frame, 0x18);
        int32_t half0 = (l0d - (l0d >> 31)) >> 1;
        int32_t half2 = (l2d - (l2d >> 31)) >> 1;
        int32_t x = half2 - half0 + 7;

        int32_t scaled = (int32_t)((uint32_t)scale * 207u);
        int32_t shifted = scaled >> 16;
        uint32_t cv = (uint32_t)shifted;
        cv = (cv & 0xffffff00u) | ((cv + 0x30u) & 0xffu);

        uint32_t finalIdx = FIELD(uint32_t, frame, 0x24);
        uint32_t objDraw = FIELD(uint32_t, arr60, (finalIdx * 8u + 4u));
        uint32_t argVt = FIELD(uint32_t, argObj, 0);

        CALL_THIS(FIELD(uint32_t, argVt, 0x18), argObj, objDraw,
                  (uint32_t)x, 0x59, cv, 0, pL0, 0);
    }
}
