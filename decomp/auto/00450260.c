#include "../decomp.h"

static void ReadValue64_45c140(uint32_t a, uint32_t b, uint32_t c, uint32_t *lo, uint32_t *hi) {
    uint64_t value = CALL64(Place_GetScreenPos, a, b, c);
    *lo = (uint32_t)value;
    *hi = (uint32_t)(value >> 32);
}

/* constructs a duel-effect object from a packed 16-bit descriptor */
GAME_FN(0x450260, THISCALL, uint8_t *, DuelEffect_Construct_450260, (uint8_t *self, uint32_t arg1, uint16_t *arg2)) {
    uint16_t *p_arg2 = arg2;
    uint32_t str1[4];
    uint32_t str2[4];
    uint32_t tmp[4];
    uint8_t *ret1;
    uint8_t *ret2;
    uint16_t u;
    uint32_t a, b, c, lo, hi;
    uint32_t anim;
    uint32_t r;
    int32_t v1, v2;
    uint32_t vtbl20, fn20;
    uint32_t vtbl_ac, fn_ac;

    CALL(sub_45cf80, self, 1);

    FIELD(uint32_t, self, 0x10) = 0;
    CALL(Ctor_413890, self + 0x20);

    FIELD(uint8_t, self, 0x9c) = (uint8_t)(uintptr_t)arg2;
    CALL(RefString_Release, self + 0x9c, 0);

    FIELD(uint32_t, self, 0x20) = 0x5da45c;
    CALL(sub_4a9cc0, self + 0xac);

    FIELD(uint32_t, self, 0x00) = 0x5db2f4;

    u = *p_arg2;
    a = u & 1u;
    b = (u >> 1) & 0x1fu;
    c = (u >> 6) & 0xffu;

    ReadValue64_45c140(a, b, c, &lo, &hi);
    FIELD(uint32_t, self, 0x14) = lo;
    FIELD(uint32_t, self, 0x18) = hi;

    u = *p_arg2;
    if ((u & 0x3e) == 0x16) {
        anim = (((u >> 6) & 0xffu) << 4) + 0x201u;
    } else {
        anim = 0x120u;
    }
    FIELD(uint32_t, self, 0x0c) = anim;

    r = CALL(Card_IsMonster, arg1);
    FIELD(uint8_t, self, 0x1c) = (uint8_t)(r != 0);

    ret1 = (uint8_t *)(uintptr_t)CALL(String_Construct, str1, (const char *)STR(0x5ebd14, "duel/effect/activate.txt"), (uint8_t *)&arg2);
    ret2 = (uint8_t *)(uintptr_t)CALL(String_Construct, str2, (const char *)STR(0x5eb5e0, "Mege/y/"), (uint8_t *)&arg1);

    CALL(StrCopyAppend_40eed0, (uint8_t *)tmp, ret2, ret1);

    vtbl20 = FIELD(uint32_t, self, 0x20);
    fn20 = *(uint32_t *)(uintptr_t)vtbl20;
    CALL_THIS(fn20, self + 0x20, tmp[0], tmp[1], tmp[2], tmp[3]);

    CALL(RefString_Release, str2, 1);
    CALL(RefString_Release, str1, 1);

    u = *p_arg2;
    if ((u & 0x3e) == 0x16) {
        v1 = GAME_VAR(int32_t, 0x5f2ffc) / 2;
        v2 = GAME_VAR(int32_t, 0x5f3000) / 2;
    } else if ((u & 0x4000) == 0) {
        v1 = GAME_VAR(int32_t, 0x5f3004);
        v2 = GAME_VAR(int32_t, 0x5f3008);
    } else {
        v1 = GAME_VAR(int32_t, 0x5f3008);
        v2 = GAME_VAR(int32_t, 0x5f3004);
    }

    vtbl_ac = FIELD(uint32_t, self, 0xac);
    fn_ac = *(uint32_t *)((uint8_t *)(uintptr_t)vtbl_ac + 0x68);
    CALL_THIS(fn_ac, self + 0xac, (uint32_t)v1, (uint32_t)v2, 0);

    FIELD(uint8_t, self, 0x126) = 1;
    CALL(sub_4ac1b0, self + 0xac, 0xffffffu);
    CALL(Surface_FillRect_4b1160, self + 0xac, 0);

    return self;
}
