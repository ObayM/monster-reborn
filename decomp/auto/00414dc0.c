#include "../decomp.h"

/* Draws the mode-dependent time/status overlays and updates global UI state. */
GAME_FN(0x414dc0, THISCALL, void, BustUpSummon_Draw, (uint8_t *self, uint8_t *arg))
{
    if (FIELD(int32_t, self, 0x14) == 4) return;

    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *g = (uint8_t *)(uintptr_t)(uint32_t)Game_Instance;

    if (FIELD(uint32_t, g, 0x3b4) == 0) {
        uint32_t r = CALL(Surface_MakeNew);
        uint8_t *field3b0 = g + 0x3b0;
        uint32_t vt0 = FIELD(uint32_t, g, 0x3b0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt0, 4), field3b0);
        if (r != 0) {
            FIELD(uint32_t, g, 0x3b4) = r;
            FIELD(uint32_t, g, 0x3bc) = (uint32_t)(uintptr_t)field3b0;
            FIELD(uint32_t, g, 0x3b8) = (uint32_t)(uintptr_t)field3b0;
        }
        uint8_t *obj = (uint8_t *)(uintptr_t)FIELD(uint32_t, g, 0x3b4);
        uint32_t vt = FIELD(uint32_t, obj, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt, 0x68), obj, 800, 600, 0);
        FIELD(uint8_t, obj, 0x7a) = 1;
    }

    uint32_t objr = FIELD(uint32_t, g, 0x3b4);
    uint32_t vtarg = FIELD(uint32_t, arg, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vtarg, 0xc),
              arg, objr, 0, 0, 0, 0, 0);

    if (FIELD(int32_t, self, 0x14) >= 0x20) {
        uint8_t *p1 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x20);
        int32_t v1 = FIELD(int32_t, p1, 0x14);
        int32_t q1 = v1 / 1000;
        int32_t rem1 = v1 % 1000;
        uint32_t vt1 = FIELD(uint32_t, arg, 0);

        FIELD(uint32_t, frame, 0x8) = (uint32_t)q1;
        FIELD(uint32_t, frame, 0x14) = vt1;
        FIELD(uint32_t, frame, 0xc) = (uint32_t)rem1;

        uint32_t r1 = CALL(ImageList_Get, self + 0x18, 2);
        uint32_t vt1b = FIELD(uint32_t, frame, 0x14);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt1b, 0x4c),
                  arg, r1, (uint32_t)q1, (uint32_t)rem1, 0, 0, 0);

        int32_t t2 = FIELD(int32_t, self, 0x14);
        uint32_t sel = (t2 != 0x40) ? 1u : 0u;
        uint8_t *p2 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x20);
        int32_t v2 = FIELD(int32_t, p2, 0x1c + sel * 8u);
        FIELD(uint32_t, frame, 0x4) = (uint32_t)v2;

        if (v2 != 0) {
            uint32_t typ = sel + 3u;
            FIELD(uint32_t, frame, 0x14) = typ;

            int32_t q2 = v2 / 1000;
            int32_t rem2 = v2 % 1000;
            uint32_t oldRem = FIELD(uint32_t, frame, 0xc);
            uint32_t oldQ = FIELD(uint32_t, frame, 0x8);
            uint32_t vt2 = FIELD(uint32_t, arg, 0);
            uint32_t remSum = (uint32_t)rem2 + oldRem;
            uint32_t qSum = (uint32_t)q2 + oldQ;
            uint32_t typ2 = FIELD(uint32_t, frame, 0x14);

            uint32_t r2 = CALL(ImageList_Get, self + 0x18, typ2);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt2, 0x4c),
                      arg, r2, qSum, remSum, 0, 0, 0);
        }

        int32_t t3 = FIELD(int32_t, self, 0x14);
        uint32_t ua = (uint32_t)t3 + ((t3 < 0) ? 7u : 0u);
        uint32_t idx = (ua >> 3) & 3u;

        if (idx != 0 && t3 < 0x10000) {
            uint32_t tblidx = FIELD(uint32_t, (uint8_t *)(uintptr_t)ADDR(BustUpSummon_FrameTable), idx * 4u);
            FIELD(uint32_t, frame, 0x14) = tblidx;

            uint8_t *p3 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x20);
            int32_t target = FIELD(int32_t, p3, tblidx * 8u + 4u);
            FIELD(uint32_t, frame, 0x4) = (uint32_t)target;

            uint8_t *outObj = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
            uint32_t outVt = FIELD(uint32_t, outObj, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)outVt, 0),
                      outObj, (uint32_t)(uintptr_t)(frame + 0x14));

            uint32_t outIdx = FIELD(uint32_t, frame, 0x14);
            uint8_t *obj18 = self + 0x18;
            uint32_t vt18 = FIELD(uint32_t, obj18, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt18, 8),
                      obj18, outIdx, 0xffffffffu);

            uint32_t table40 = FIELD(uint32_t, self, 0x40);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)table40, outIdx * 4u) = 0;

            int32_t qT = target / 1000;
            int32_t remT = target % 1000;
            uint32_t oldRem = FIELD(uint32_t, frame, 0xc);
            uint32_t vt3 = FIELD(uint32_t, arg, 0);
            uint32_t remSum = (uint32_t)remT + oldRem;
            FIELD(uint32_t, frame, 0x4) = vt3;
            uint32_t oldQ = FIELD(uint32_t, frame, 0x8);
            uint32_t qSum = (uint32_t)qT + oldQ;
            uint32_t outIdx2 = FIELD(uint32_t, frame, 0x14);
            uint32_t p78 = FIELD(uint32_t, self, 0x78);
            uint32_t tex = FIELD(uint32_t, (uint8_t *)(uintptr_t)p78, outIdx2 * 8u + 4u);
            uint32_t vt3f = FIELD(uint32_t, frame, 0x4);

            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt3f, 0x4c),
                      arg, tex, qSum, remSum, 0, 0, 0);
        }

        int32_t t4 = FIELD(int32_t, self, 0x14);
        if (t4 < 0x60) {
            uint32_t idxG = ((uint32_t)t4 * 2u - 0x40u) & 0x1ffu;
            FIELD(uint32_t, frame, 0x14) = 1u;

            uint8_t *p4 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x20);
            int32_t baseVal = FIELD(int32_t, p4, 0xc);
            uint8_t *outObj2 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
            int32_t tblVal = FIELD(int32_t, (uint8_t *)(uintptr_t)ADDR(Math_Cosines), idxG * 4u);
            FIELD(uint32_t, frame, 0x4) = (uint32_t)baseVal;

            uint32_t shifted = ((uint32_t)tblVal >> 8) |
                               ((tblVal < 0) ? 0xFF000000u : 0u);

            uint32_t outVt2 = FIELD(uint32_t, outObj2, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)outVt2, 0),
                      outObj2, (uint32_t)(uintptr_t)(frame + 0x14));

            uint32_t outIdx = FIELD(uint32_t, frame, 0x14);
            uint8_t *obj18 = self + 0x18;
            uint32_t vt18 = FIELD(uint32_t, obj18, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt18, 8),
                      obj18, outIdx, 0xffffffffu);

            uint32_t table40 = FIELD(uint32_t, self, 0x40);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)table40, outIdx * 4u) = 0;

            int32_t q3 = baseVal / 1000;
            int32_t rem3 = baseVal % 1000;
            uint32_t vt4 = FIELD(uint32_t, arg, 0);
            FIELD(uint32_t, frame, 0x4) = vt4;

            uint32_t outIdx2 = FIELD(uint32_t, frame, 0x14);
            uint32_t p78 = FIELD(uint32_t, self, 0x78);
            uint32_t tex = FIELD(uint32_t, (uint8_t *)(uintptr_t)p78, outIdx2 * 8u + 4u);
            uint32_t vt4f = FIELD(uint32_t, frame, 0x4);

            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt4f, 0x48),
                      arg, tex, (uint32_t)q3, (uint32_t)rem3, shifted, 0, 0, 0);
        }
    }

    int32_t t5 = FIELD(int32_t, self, 0x14);
    if (t5 >= 0x100) {
        uint32_t corner = (uint32_t)t5 * 4u - 0x400u;
        FIELD(uint32_t, frame, 0x14) = 7u;

        uint8_t *outObj3 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
        uint32_t outVt3 = FIELD(uint32_t, outObj3, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)outVt3, 0),
                  outObj3, (uint32_t)(uintptr_t)(frame + 0x14));

        uint32_t outIdx = FIELD(uint32_t, frame, 0x14);
        uint8_t *obj18 = self + 0x18;
        uint32_t vt18 = FIELD(uint32_t, obj18, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt18, 8),
                  obj18, outIdx, 0xffffffffu);

        uint32_t table40 = FIELD(uint32_t, self, 0x40);
        FIELD(uint32_t, (uint8_t *)(uintptr_t)table40, outIdx * 4u) = 0;

        uint32_t p78 = FIELD(uint32_t, self, 0x78);
        uint32_t tex = FIELD(uint32_t, (uint8_t *)(uintptr_t)p78, outIdx * 8u + 4u);
        uint8_t *texp = (uint8_t *)(uintptr_t)tex;
        uint32_t texVt = FIELD(uint32_t, texp, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)texVt, 0x38),
                  texp, (uint32_t)(uintptr_t)(frame + 0x8),
                  (uint32_t)(uintptr_t)(frame + 0x4));

        FIELD(uint32_t, frame, 0x14) = 7u;
        uint8_t *outObj4 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
        uint32_t outVt4 = FIELD(uint32_t, outObj4, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)outVt4, 0),
                  outObj4, (uint32_t)(uintptr_t)(frame + 0x14));

        uint32_t outIdx2 = FIELD(uint32_t, frame, 0x14);
        uint32_t vt18b = FIELD(uint32_t, obj18, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt18b, 8),
                  obj18, outIdx2, 0xffffffffu);

        uint32_t table40b = FIELD(uint32_t, self, 0x40);
        FIELD(uint32_t, (uint8_t *)(uintptr_t)table40b, outIdx2 * 4u) = 0;

        uint32_t valF4 = FIELD(uint32_t, frame, 0x4);
        int32_t valF8 = (int32_t)FIELD(uint32_t, frame, 0x8);
        uint32_t arg4 = 0x250u - valF4;
        int32_t half = valF8 / 2;
        uint32_t arg3 = 0x190u - (uint32_t)half;
        uint32_t outIdx3 = FIELD(uint32_t, frame, 0x14);
        uint32_t p78b = FIELD(uint32_t, self, 0x78);
        uint32_t tex2 = FIELD(uint32_t, (uint8_t *)(uintptr_t)p78b, outIdx3 * 8u + 4u);

        CALL(Status_DrawGradientSpan, (uint32_t)(uintptr_t)arg, tex2, arg3, arg4, corner);
    }

    int32_t modeEnd = FIELD(int32_t, self, 0x14);
    if (modeEnd >= 0x10060) {
        FIELD(uint8_t, self, 4) = 0;
        uint32_t p = DuelTransition_Instance;
        if (p != 0) FIELD(uint8_t, (uint8_t *)(uintptr_t)p, 5) = 0;
        CALL(DuelField_UpdateMusic);
    }
}
