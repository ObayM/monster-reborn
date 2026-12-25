#include "../decomp.h"

static uint32_t rd32_41f870(uint32_t a) { return *(uint32_t *)(uintptr_t)a; }
static void wr32_41f870(uint32_t a, uint32_t v) { *(uint32_t *)(uintptr_t)a = v; }
static uint16_t rd16_41f870(uint32_t a) { return *(uint16_t *)(uintptr_t)a; }
static uint32_t vfn_41f870(uint32_t obj, uint32_t off) {
    return rd32_41f870(rd32_41f870(obj) + off);
}
static int32_t mul32_41f870(int32_t a, int32_t b) {
    return (int32_t)((uint32_t)a * (uint32_t)b);
}

/* draws a numeric value with two different layouts depending on the input count */
GAME_FN(0x41f870, THISCALL, void, sub_41f870, (uint32_t self, uint32_t arg1)) {
    uint32_t frame = (uint32_t)(uintptr_t)guest_frame();
    int32_t count = (int32_t)rd32_41f870(self + 0x10);
    if (count == 0) return;

    if (count <= 0x80) {
        uint32_t w = (uint32_t)rd16_41f870(self + 0x1a);
        uint64_t res = CALL64(Place_GetScreenPos, w & 1u, (w >> 1) & 0x1fu, (w >> 6) & 0xffu);
        int32_t low = (int32_t)(uint32_t)res;
        int32_t high = (int32_t)(uint32_t)(res >> 32);
        wr32_41f870(frame + 0x28, (uint32_t)low);
        wr32_41f870(frame + 0x2c, (uint32_t)high);

        int32_t qraw = count / 4;
        wr32_41f870(frame + 0x20, (uint32_t)qraw);
        int32_t qclamp = qraw;
        if (qraw > 0x19) qclamp = 0x19;
        wr32_41f870(frame + 0x10, (uint32_t)qclamp);

        uint32_t g = GAME_VAR(uint32_t, 0x5f3014);

        uint32_t obj50 = rd32_41f870(g + 0x50);
        CALL_THIS(vfn_41f870(obj50, 0), obj50, frame + 0x10);
        uint32_t id = rd32_41f870(frame + 0x10);
        CALL_THIS(vfn_41f870(g, 0x08), g, id, 0xffffffffu);
        uint32_t arr = rd32_41f870(g + 0x28);
        wr32_41f870(arr + id * 4u, 0);
        uint32_t table = rd32_41f870(g + 0x60);
        uint32_t obj1 = rd32_41f870(table + id * 8u + 4u);

        CALL_THIS(vfn_41f870(obj1, 0x38), obj1, frame + 0x14, frame + 0x1c);
        int32_t v1 = (int32_t)rd32_41f870(frame + 0x14);
        int32_t v2 = (int32_t)rd32_41f870(frame + 0x1c);
        uint32_t pvt = rd32_41f870(arg1);
        wr32_41f870(frame + 0x10, pvt);
        int32_t x1 = low - v1 / 2;
        int32_t y1 = high - v2 / 2 - 0x10;
        CALL_THIS(rd32_41f870(pvt + 0x08), arg1, obj1, (uint32_t)x1, (uint32_t)y1, 0, 0, 0);

        wr32_41f870(frame + 0x10, 0);
        obj50 = rd32_41f870(g + 0x50);
        CALL_THIS(vfn_41f870(obj50, 0), obj50, frame + 0x10);
        id = rd32_41f870(frame + 0x10);
        CALL_THIS(vfn_41f870(g, 0x08), g, id, 0xffffffffu);
        arr = rd32_41f870(g + 0x28);
        wr32_41f870(arr + id * 4u, 0);
        table = rd32_41f870(g + 0x60);
        uint32_t obj2 = rd32_41f870(table + id * 8u + 4u);
        wr32_41f870(frame + 0x24, obj2);

        CALL_THIS(vfn_41f870(obj2, 0x38), obj2, frame + 0x14, frame + 0x1c);

        int32_t num = (int32_t)rd32_41f870(self + 0x14);
        if (num != 0) {
            int32_t A = (int32_t)rd32_41f870(frame + 0x20) - 16;
            wr32_41f870(frame + 0x20, (uint32_t)A);

            int32_t cur_num = num;
            do {
                int32_t digit = cur_num % 10;
                int32_t v1_l = (int32_t)rd32_41f870(frame + 0x14);
                int32_t v2_l = (int32_t)rd32_41f870(frame + 0x1c);
                int32_t maxA = (A < 0) ? 0 : A;
                int32_t scale = 0x20 - maxA;

                int32_t q1 = mul32_41f870(digit, v1_l) / 10;
                int32_t q2 = mul32_41f870(digit + 1, v1_l) / 10;
                int32_t base_div = v1_l / 10;
                int32_t step = mul32_41f870(scale, base_div) / 16;
                int32_t W = mul32_41f870(scale, v2_l) / 16;

                int32_t curLow = (int32_t)rd32_41f870(frame + 0x28);
                int32_t curHigh = (int32_t)rd32_41f870(frame + 0x2c);
                int32_t X = curLow - step / 2;
                int32_t Y = curHigh - W / 2 + 0x16;
                uint32_t arg4 = (uint32_t)maxA << 4;

                uint32_t pvt2 = rd32_41f870(arg1);
                wr32_41f870(frame + 0x3c, 0);
                wr32_41f870(frame + 0x38, (uint32_t)q1);
                wr32_41f870(frame + 0x44, (uint32_t)v2_l);
                wr32_41f870(frame + 0x40, (uint32_t)q2);
                wr32_41f870(frame + 0x34, (uint32_t)W);
                wr32_41f870(frame + 0x10, pvt2);
                wr32_41f870(frame + 0x30, (uint32_t)step);

                CALL_THIS(rd32_41f870(pvt2 + 0x48), arg1, obj2,
                          (uint32_t)X, (uint32_t)Y, arg4,
                          frame + 0x38, frame + 0x30, 0);

                cur_num = cur_num / 10;
                int32_t next_v1 = (int32_t)rd32_41f870(frame + 0x14);
                curLow -= next_v1 / 10;
                wr32_41f870(frame + 0x28, (uint32_t)curLow);
            } while (cur_num != 0);
        }
        return;
    } else {
        uint32_t w = (uint32_t)rd16_41f870(self + 0x1a);
        uint64_t res = CALL64(Place_GetScreenPos, w & 1u, (w >> 1) & 0x1fu, (w >> 6) & 0xffu);
        int32_t low = (int32_t)(uint32_t)res;
        int32_t high = (int32_t)(uint32_t)(res >> 32);
        wr32_41f870(frame + 0x30, (uint32_t)low);
        wr32_41f870(frame + 0x34, (uint32_t)high);

        int32_t k = (count - 0x80) / 4;
        wr32_41f870(frame + 0x20, (uint32_t)k);
        int32_t B = 0x0f - k;
        if (B < 1) B = 1;
        wr32_41f870(frame + 0x14, (uint32_t)B);

        uint32_t g = GAME_VAR(uint32_t, 0x5f3014);

        uint32_t obj50 = rd32_41f870(g + 0x50);
        CALL_THIS(vfn_41f870(obj50, 0), obj50, frame + 0x14);
        uint32_t id = rd32_41f870(frame + 0x14);
        CALL_THIS(vfn_41f870(g, 0x08), g, id, 0xffffffffu);
        uint32_t arr = rd32_41f870(g + 0x28);
        wr32_41f870(arr + id * 4u, 0);
        uint32_t table = rd32_41f870(g + 0x60);
        uint32_t obj1 = rd32_41f870(table + id * 8u + 4u);

        CALL_THIS(vfn_41f870(obj1, 0x38), obj1, frame + 0x10, frame + 0x1c);
        int32_t v1 = (int32_t)rd32_41f870(frame + 0x10);
        int32_t v2 = (int32_t)rd32_41f870(frame + 0x1c);
        uint32_t pvt = rd32_41f870(arg1);
        wr32_41f870(frame + 0x24, pvt);
        int32_t x1 = low - v1 / 2;
        int32_t y1 = high - v2 / 2 - 0x10;
        CALL_THIS(rd32_41f870(pvt + 0x08), arg1, obj1, (uint32_t)x1, (uint32_t)y1, 0, 0, 0);

        wr32_41f870(frame + 0x14, 0);
        obj50 = rd32_41f870(g + 0x50);
        CALL_THIS(vfn_41f870(obj50, 0), obj50, frame + 0x14);
        id = rd32_41f870(frame + 0x14);
        CALL_THIS(vfn_41f870(g, 0x08), g, id, 0xffffffffu);
        arr = rd32_41f870(g + 0x28);
        wr32_41f870(arr + id * 4u, 0);
        table = rd32_41f870(g + 0x60);
        uint32_t obj2 = rd32_41f870(table + id * 8u + 4u);
        wr32_41f870(frame + 0x28, obj2);

        CALL_THIS(vfn_41f870(obj2, 0x38), obj2, frame + 0x10, frame + 0x1c);

        int32_t num = (int32_t)rd32_41f870(self + 0x14);
        if (num != 0) {
            int32_t kk = (int32_t)rd32_41f870(frame + 0x20);
            int32_t D = 0x10 - kk;
            int32_t E = 0x20 - D;
            uint32_t F = (uint32_t)D << 4;
            wr32_41f870(frame + 0x24, (uint32_t)E);
            wr32_41f870(frame + 0x20, F);

            int32_t cur_num = num;
            do {
                int32_t digit = cur_num % 10;
                int32_t v1_l = (int32_t)rd32_41f870(frame + 0x10);
                int32_t v2_l = (int32_t)rd32_41f870(frame + 0x1c);
                int32_t curLow = (int32_t)rd32_41f870(frame + 0x30);

                int32_t q1 = mul32_41f870(digit, v1_l) / 10;
                int32_t q2 = mul32_41f870(digit + 1, v1_l) / 10;
                int32_t base_div = v1_l / 10;
                int32_t step = mul32_41f870(base_div, E) / 16;
                int32_t W = mul32_41f870(E, v2_l) / 16;

                int32_t curHigh = (int32_t)rd32_41f870(frame + 0x34);
                int32_t X = curLow - step / 2;
                int32_t Y = curHigh - W / 2 + 0x16;

                uint32_t pvt2 = rd32_41f870(arg1);
                wr32_41f870(frame + 0x3c, 0);
                wr32_41f870(frame + 0x38, (uint32_t)q1);
                wr32_41f870(frame + 0x44, (uint32_t)v2_l);
                wr32_41f870(frame + 0x40, (uint32_t)q2);
                wr32_41f870(frame + 0x18, (uint32_t)W);
                wr32_41f870(frame + 0x14, (uint32_t)step);

                CALL_THIS(rd32_41f870(pvt2 + 0x48), arg1, obj2,
                          (uint32_t)X, (uint32_t)Y, F,
                          frame + 0x38, frame + 0x14, 0);

                cur_num = cur_num / 10;
                int32_t next_v1 = (int32_t)rd32_41f870(frame + 0x10);
                curLow -= next_v1 / 10;
                wr32_41f870(frame + 0x30, (uint32_t)curLow);
            } while (cur_num != 0);
        }
    }
}
