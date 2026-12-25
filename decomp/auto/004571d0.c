#include "../decomp.h"

/* constructor for the duel effect coin object */
GAME_FN(0x4571d0, THISCALL, uint32_t, CoinEffect_Construct, (uint8_t *self, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *edi = self + 0x28;

    CALL(ScreenObject_Construct, self, 1);
    *(uint32_t *)(frame + 0x18) = (uint32_t)edi;
    CALL(ImageList_ConstructBase, edi);
    CALL(Vector_Construct, edi + 0x5c);

    *(uint32_t *)(edi + 0x00) = ADDR(ImageList_Vtable);
    *(uint8_t  *)(edi + 0x6c) = 0;
    *(uint32_t *)(edi + 0x78) = 0;
    *(uint32_t *)(edi + 0x74) = 0;
    *(uint32_t *)(edi + 0x70) = 0;

    *(uint8_t *)(edi + 0x7c) = (uint8_t)arg0;
    CALL(String_Tidy, edi + 0x7c, 0);

    *(uint32_t *)(edi + 0x00) = ADDR(Layout_Vtable);
    CALL(Surface_Construct, self + 0xb4);

    *(uint32_t *)(self + 0x00) = ADDR(CoinEffect_Vtable);

    uint32_t ret1 = CALL(String_Construct, frame + 0x38, STR(0x5eba6c, "duel/effect/coin.txt"), frame + 0x12);
    *(uint32_t *)(frame + 0x18) = ret1;

    uint32_t ret2 = CALL(String_Construct, frame + 0x28, STR(0x5eb5e0, "Mege/y/"), frame + 0x13);

    uint32_t first_ptr = *(uint32_t *)(frame + 0x18);
    uint32_t tmp[4];
    CALL(String_Concat, tmp, ret2, first_ptr);

    CALL_THIS(*(uint32_t *)(*(uint32_t *)edi), edi, tmp[0], tmp[1], tmp[2], tmp[3]);

    CALL(String_Tidy, frame + 0x28, 1);
    CALL(String_Tidy, frame + 0x38, 1);

    *(uint32_t *)(self + 0x0c) = 0x110;
    *(uint32_t *)(self + 0x10) = 0xffffff80;

    uint32_t word = *(uint16_t *)arg0;
    uint32_t bit0 = word & 1u;
    uint32_t bits1 = (word >> 1) & 0x1fu;
    uint32_t bits6 = (word >> 6) & 0xffu;

    uint64_t res = CALL64(Place_GetScreenPos, bit0, bits1, bits6);
    *(uint32_t *)(self + 0x20) = (uint32_t)res;
    *(uint32_t *)(self + 0x24) = (uint32_t)(res >> 32);
    *(uint32_t *)(self + 0x18) = arg1;
    *(uint32_t *)(self + 0x14) = arg3;
    *(uint32_t *)(self + 0x1c) = arg2;

    uint32_t obj1 = *(uint32_t *)(edi + 0x50);
    *(uint32_t *)(frame + 0x58) = 0;
    uint32_t vt1 = *(uint32_t *)obj1;
    CALL_THIS(*(uint32_t *)vt1, obj1, frame + 0x58);

    uint32_t idx = *(uint32_t *)(frame + 0x58);
    uint32_t vt_edi = *(uint32_t *)edi;
    CALL_THIS(*(uint32_t *)(vt_edi + 8), edi, idx, 0xffffffffu);

    uint32_t arr1 = *(uint32_t *)(edi + 0x28);
    uint32_t idx2 = *(uint32_t *)(frame + 0x58);
    *(uint32_t *)(arr1 + idx2 * 4) = 0;

    uint32_t arr2 = *(uint32_t *)(edi + 0x60);
    uint32_t obj2 = *(uint32_t *)(arr2 + idx2 * 8 + 4);
    uint32_t vt2 = *(uint32_t *)obj2;
    CALL_THIS(*(uint32_t *)(vt2 + 0x38), obj2, frame + 0x14, frame + 0x1c);

    int32_t num = *(int32_t *)(frame + 0x14);
    uint32_t div_obj = *(uint32_t *)(self + 0x30);
    int32_t den = *(int32_t *)(div_obj + 4);
    int32_t quot = num / den;
    uint32_t val1c = *(uint32_t *)(frame + 0x1c);
    *(uint32_t *)(frame + 0x14) = (uint32_t)quot;

    uint32_t ebp_vt = *(uint32_t *)(self + 0xb4);
    CALL_THIS(*(uint32_t *)(ebp_vt + 0x68), self + 0xb4, (uint32_t)quot, val1c, 1);

    *(uint8_t *)(self + 0x12e) = 1;
    return (uint32_t)self;
}
