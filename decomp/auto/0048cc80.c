#include "../decomp.h"

static int32_t asr32(int32_t x, int n) {
    uint32_t ux = (uint32_t)x;
    if (x >= 0) return (int32_t)(ux >> n);
    return (int32_t)(~((~ux) >> n));
}

static uint8_t *p32(uint32_t a) {
    return (uint8_t *)(uintptr_t)a;
}

/* draws/updates up to three gauge pieces using accumulated time and selection values */
GAME_FN(0x48cc80, THISCALL, void, TutorialBustUp_Draw, (uint8_t *self, uint8_t *param)) {
    if (*(int32_t *)(self + 0x14) <= 0x10) return;

    uint8_t *gf = (uint8_t *)guest_frame();
    uint8_t *esi = self + 0x28;

    uint8_t *objA = p32(CALL(ImageList_Get, esi, 0));
    uint32_t vtA = *(uint32_t *)objA;
    CALL_THIS(*(uint32_t *)p32(vtA + 0x38), objA, gf + 0x1c, gf + 0x24);

    uint8_t *p30 = p32(*(uint32_t *)(self + 0x30));
    int32_t val0 = *(int32_t *)(p30 + 4);
    int32_t quot0 = val0 / 1000;
    int32_t rem0 = val0 % 1000;
    *(int32_t *)(gf + 0x14) = rem0;

    int32_t v1 = *(int32_t *)(gf + 0x1c);
    int32_t half1 = v1 / 2;
    int32_t sum1 = (int32_t)((uint32_t)half1 + (uint32_t)quot0);

    int32_t field14 = *(int32_t *)(self + 0x14);
    uint32_t table_index = ((uint32_t)(field14 / 2) - 0x80u) & 0x1ffu;
    uint32_t coeff = 0x10000u - *(uint32_t *)p32(ADDR(Math_Cosines) + table_index * 4u);

    int32_t iVar3;
    if (sum1 < 400) {
        uint32_t factor = (uint32_t)quot0 + (uint32_t)v1;
        uint32_t prod = coeff * factor;
        uint32_t adj = ((int32_t)prod < 0) ? 0xffffu : 0u;
        int32_t shifted = asr32((int32_t)(prod + adj), 16);
        iVar3 = (int32_t)(0u - (uint32_t)shifted);
    } else {
        uint32_t factor = 800u - (uint32_t)quot0;
        uint32_t prod = coeff * factor;
        uint32_t adj = ((int32_t)prod < 0) ? 0xffffu : 0u;
        iVar3 = asr32((int32_t)(prod + adj), 16);
    }

    int32_t newtime = (int32_t)((uint32_t)quot0 + (uint32_t)iVar3);
    *(int32_t *)(gf + 0x10) = newtime;

    uint32_t vt_param = *(uint32_t *)param;
    uint8_t *slot_idx = gf + 0x5c;

    uint8_t *objB = p32(CALL(ImageList_Get, esi, 0));
    CALL_THIS(*(uint32_t *)p32(vt_param + 0x4c), param, objB,
              (uint32_t)newtime, (uint32_t)rem0, 0, 0, 0);

    *(uint32_t *)(gf + 0x3c) = 2;
    *(uint32_t *)(gf + 0x40) = 2;
    *(uint32_t *)(gf + 0x38) = 1;
    *(uint32_t *)(gf + 0x44) = 1;

    int32_t sel_index = *(int32_t *)(self + 0x20);
    int32_t sel;
    if (sel_index < 4) sel = *(int32_t *)(gf + 0x38 + sel_index * 4);
    else sel = 0;
    *(int32_t *)(gf + 0x18) = sel;

    uint8_t *objC = p32(CALL(ImageList_Get, esi, 1));
    uint8_t *srcC = objC + 0x18;
    *(uint32_t *)(gf + 0x28) = *(uint32_t *)(srcC + 0);
    *(uint32_t *)(gf + 0x2c) = *(uint32_t *)(srcC + 4);
    *(uint32_t *)(gf + 0x30) = *(uint32_t *)(srcC + 8);
    *(uint32_t *)(gf + 0x34) = *(uint32_t *)(srcC + 12);

    int32_t half = *(int32_t *)(gf + 0x34) / 2;
    if (sel == 1) *(int32_t *)(gf + 0x34) = half;
    else *(int32_t *)(gf + 0x2c) = half;

    if (sel != 0) {
        uint8_t *p30_1 = p32(*(uint32_t *)(self + 0x30));
        uint8_t *obj78_1 = p32(*(uint32_t *)(self + 0x78));
        *(uint32_t *)slot_idx = 1;
        int32_t val1 = *(int32_t *)(p30_1 + 0x0c);

        uint32_t vt78_1 = *(uint32_t *)obj78_1;
        CALL_THIS(*(uint32_t *)p32(vt78_1), obj78_1, slot_idx);
        uint32_t idx1 = *(uint32_t *)slot_idx;

        uint8_t *list1 = self + 0x28;
        uint32_t vt_list1 = *(uint32_t *)list1;
        CALL_THIS(*(uint32_t *)p32(vt_list1 + 8), list1, idx1, 0xffffffffu);

        uint8_t *arr50_1 = p32(*(uint32_t *)(self + 0x50));
        *(uint32_t *)(arr50_1 + idx1 * 4) = 0;

        uint32_t vt_arg1 = *(uint32_t *)param;
        int32_t q1 = val1 / 1000;
        int32_t r1 = val1 % 1000;
        uint32_t t1 = (uint32_t)q1 + (uint32_t)newtime;
        uint32_t rem1 = (uint32_t)r1 + (uint32_t)rem0;
        uint8_t *arr88_1 = p32(*(uint32_t *)(self + 0x88));
        uint32_t arg1 = *(uint32_t *)(arr88_1 + idx1 * 8 + 4);

        CALL_THIS(*(uint32_t *)p32(vt_arg1 + 8), param, arg1,
                  t1, rem1, gf + 0x28, 0, 0);
    }

    uint8_t *obj78_2 = p32(*(uint32_t *)(self + 0x78));
    *(uint32_t *)slot_idx = 2;
    uint32_t vt78_2 = *(uint32_t *)obj78_2;
    CALL_THIS(*(uint32_t *)p32(vt78_2), obj78_2, slot_idx);
    uint32_t idx2 = *(uint32_t *)slot_idx;

    uint8_t *list2 = self + 0x28;
    uint32_t vt_list2 = *(uint32_t *)list2;
    CALL_THIS(*(uint32_t *)p32(vt_list2 + 8), list2, idx2, 0xffffffffu);

    uint8_t *arr50_2 = p32(*(uint32_t *)(self + 0x50));
    *(uint32_t *)(arr50_2 + idx2 * 4) = 0;

    uint8_t *arr88_2 = p32(*(uint32_t *)(self + 0x88));
    uint8_t *src2 = p32(*(uint32_t *)(arr88_2 + idx2 * 8 + 4)) + 0x18;
    *(uint32_t *)(gf + 0x28) = *(uint32_t *)(src2 + 0);
    *(uint32_t *)(gf + 0x2c) = *(uint32_t *)(src2 + 4);
    *(uint32_t *)(gf + 0x30) = *(uint32_t *)(src2 + 8);
    *(uint32_t *)(gf + 0x34) = *(uint32_t *)(src2 + 12);

    int32_t half2 = *(int32_t *)(gf + 0x34) / 2;
    if (sel == 1) *(int32_t *)(gf + 0x34) = half2;
    else *(int32_t *)(gf + 0x2c) = half2;

    if (sel != 0) {
        uint8_t *p30_2 = p32(*(uint32_t *)(self + 0x30));
        uint8_t *obj78_2b = p32(*(uint32_t *)(self + 0x78));
        *(uint32_t *)slot_idx = 2;
        int32_t val2 = *(int32_t *)(p30_2 + 0x14);

        uint32_t vt78_2b = *(uint32_t *)obj78_2b;
        CALL_THIS(*(uint32_t *)p32(vt78_2b), obj78_2b, slot_idx);
        uint32_t idx2b = *(uint32_t *)slot_idx;

        uint8_t *list2b = self + 0x28;
        uint32_t vt_list2b = *(uint32_t *)list2b;
        CALL_THIS(*(uint32_t *)p32(vt_list2b + 8), list2b, idx2b, 0xffffffffu);

        uint8_t *arr50_2b = p32(*(uint32_t *)(self + 0x50));
        *(uint32_t *)(arr50_2b + idx2b * 4) = 0;

        uint32_t vt_arg2 = *(uint32_t *)param;
        int32_t q2 = val2 / 1000;
        int32_t r2 = val2 % 1000;
        uint32_t t2 = (uint32_t)q2 + (uint32_t)newtime;
        uint32_t rem2 = (uint32_t)r2 + (uint32_t)rem0;
        uint8_t *arr88_2b = p32(*(uint32_t *)(self + 0x88));
        uint32_t arg2 = *(uint32_t *)(arr88_2b + idx2b * 8 + 4);

        CALL_THIS(*(uint32_t *)p32(vt_arg2 + 8), param, arg2,
                  t2, rem2, gf + 0x28, 0, 0);
    }

    if (*(uint32_t *)(self + 0x24) == 0) return;

    *(uint32_t *)(gf + 0x3c) = 1;
    *(uint32_t *)(gf + 0x40) = 1;
    *(uint32_t *)(gf + 0x50) = 1;
    *(uint32_t *)(gf + 0x54) = 1;
    *(uint32_t *)(gf + 0x38) = 0;
    *(uint32_t *)(gf + 0x44) = 2;
    *(uint32_t *)(gf + 0x48) = 2;
    *(uint32_t *)(gf + 0x4c) = 2;

    uint32_t sel3_index = *(uint32_t *)(self + 0x1c) & 7u;
    int32_t sel3 = *(int32_t *)(gf + 0x38 + sel3_index * 4);

    uint8_t *obj78_3 = p32(*(uint32_t *)(self + 0x78));
    *(uint32_t *)slot_idx = 3;
    uint32_t vt78_3 = *(uint32_t *)obj78_3;
    CALL_THIS(*(uint32_t *)p32(vt78_3), obj78_3, slot_idx);
    uint32_t idx3 = *(uint32_t *)slot_idx;

    uint8_t *list3 = self + 0x28;
    uint32_t vt_list3 = *(uint32_t *)list3;
    CALL_THIS(*(uint32_t *)p32(vt_list3 + 8), list3, idx3, 0xffffffffu);

    uint8_t *arr50_3 = p32(*(uint32_t *)(self + 0x50));
    *(uint32_t *)(arr50_3 + idx3 * 4) = 0;

    uint8_t *arr88_3 = p32(*(uint32_t *)(self + 0x88));
    uint8_t *src3 = p32(*(uint32_t *)(arr88_3 + idx3 * 8 + 4)) + 0x18;
    *(uint32_t *)(gf + 0x28) = *(uint32_t *)(src3 + 0);
    *(uint32_t *)(gf + 0x2c) = *(uint32_t *)(src3 + 4);
    *(uint32_t *)(gf + 0x30) = *(uint32_t *)(src3 + 8);
    *(uint32_t *)(gf + 0x34) = *(uint32_t *)(src3 + 12);

    int32_t half3 = *(int32_t *)(gf + 0x34) / 2;
    if (sel3 == 1) *(int32_t *)(gf + 0x34) = half3;
    else *(int32_t *)(gf + 0x2c) = half3;

    if (sel3 == 0) return;

    uint8_t *p30_3 = p32(*(uint32_t *)(self + 0x30));
    *(uint32_t *)slot_idx = 3;
    int32_t val3 = *(int32_t *)(p30_3 + 0x1c);

    uint8_t *obj78_3b = p32(*(uint32_t *)(self + 0x78));
    uint32_t vt78_3b = *(uint32_t *)obj78_3b;
    CALL_THIS(*(uint32_t *)p32(vt78_3b), obj78_3b, slot_idx);
    uint32_t idx3b = *(uint32_t *)slot_idx;

    uint8_t *list3b = self + 0x28;
    uint32_t vt_list3b = *(uint32_t *)list3b;
    CALL_THIS(*(uint32_t *)p32(vt_list3b + 8), list3b, idx3b, 0xffffffffu);

    uint8_t *arr50_3b = p32(*(uint32_t *)(self + 0x50));
    *(uint32_t *)(arr50_3b + idx3b * 4) = 0;

    uint32_t vt_arg3 = *(uint32_t *)param;
    int32_t q3 = val3 / 1000;
    int32_t r3 = val3 % 1000;
    uint32_t t3 = (uint32_t)q3 + (uint32_t)newtime;
    uint32_t rem3 = (uint32_t)r3 + (uint32_t)rem0;
    uint8_t *arr88_3b = p32(*(uint32_t *)(self + 0x88));
    uint32_t arg3 = *(uint32_t *)(arr88_3b + idx3b * 8 + 4);

    CALL_THIS(*(uint32_t *)p32(vt_arg3 + 8), param, arg3,
              t3, rem3, gf + 0x28, 0, 0);
}
