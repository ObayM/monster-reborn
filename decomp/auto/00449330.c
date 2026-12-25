#include "../decomp.h"

/* builds the duel field/effect manager object and its subobjects */
GAME_FN(0x449330, THISCALL, uint8_t *, sub_449330, (uint8_t *self)) {
    uint8_t alloc[2];
    uint32_t str1[4];
    uint32_t str2[4];
    uint32_t tmp[4];
    uint8_t *obj1;
    uint8_t *obj2;
    uint8_t *obj3;
    uint32_t *vtbl;
    uint32_t fieldStr;
    uint32_t prefixStr;
    uint32_t chinkaStr;
    uint32_t prefixStr2;

    alloc[0] = ORIG_STACK(uint8_t, 0x12);
    alloc[1] = ORIG_STACK(uint8_t, 0x13);

    CALL(sub_45cf80, self, 1);

    obj1 = self + 0x28;
    CALL(sub_417f80, obj1);
    CALL(sub_44c710, obj1 + 0x5c);
    FIELD(uint32_t, obj1, 0x00) = 0x5da4b0;
    FIELD(uint8_t, obj1, 0x6c) = 0;
    FIELD(uint32_t, obj1, 0x78) = 0;
    FIELD(uint32_t, obj1, 0x74) = 0;
    FIELD(uint32_t, obj1, 0x70) = 0;
    CALL(sub_486050, obj1 + 0x7c, &alloc[0]);
    FIELD(uint32_t, obj1, 0x00) = 0x5da45c;

    obj2 = self + 0xb4;
    CALL(sub_417f80, obj2);
    CALL(sub_44c710, obj2 + 0x5c);
    FIELD(uint32_t, obj2, 0x00) = 0x5da4b0;
    FIELD(uint8_t, obj2, 0x6c) = 0;
    FIELD(uint32_t, obj2, 0x78) = 0;
    FIELD(uint32_t, obj2, 0x74) = 0;
    FIELD(uint32_t, obj2, 0x70) = 0;
    CALL(sub_486050, obj2 + 0x7c, &alloc[0]);
    FIELD(uint32_t, obj2, 0x00) = 0x5da45c;

    obj3 = self + 0x140;
    CALL(sub_45cf80, obj3, 1);
    FIELD(uint32_t, obj3, 0x00) = 0x5db070;
    FIELD(uint8_t *, obj3, 0x18) = obj1;
    FIELD(uint8_t, obj3, 0x04) = 0;
    FIELD(uint32_t, obj3, 0x0c) = 0xf00;
    FIELD(uint32_t, self, 0x160) = 0;
    FIELD(uint32_t, self, 0x15c) = 0x5da700;
    FIELD(uint32_t, self, 0x168) = 0;
    FIELD(uint32_t, self, 0x164) = 0;

    FIELD(uint32_t, self, 0x00) = 0x5db060;
    GAME_VAR(uint8_t *, 0x5f3244) = self;
    FIELD(uint32_t, self, 0x0c) = 0xffffff00;

    fieldStr = CALL(String_Construct, (uint8_t *)str2, (const char *)STR(0x5ebb24, "duel/field/field.txt"), &alloc[0]);
    prefixStr = CALL(String_Construct, (uint8_t *)str1, (const char *)STR(0x5eb5e0, "Mege/y/"), &alloc[1]);
    CALL(StrCopyAppend_40eed0, (uint8_t *)tmp, prefixStr, fieldStr);

    vtbl = FIELD(uint32_t *, obj1, 0x00);
    CALL_THIS(vtbl[0], obj1, tmp[0], tmp[1], tmp[2], tmp[3]);

    CALL(RefString_Release, (uint8_t *)str1, 1);
    CALL(RefString_Release, (uint8_t *)str2, 1);

    chinkaStr = CALL(String_Construct, (uint8_t *)str1, (const char *)STR(0x5ebb0c, "duel/effect/chinka.txt"), &alloc[1]);
    prefixStr2 = CALL(String_Construct, (uint8_t *)str2, (const char *)STR(0x5eb5e0, "Mege/y/"), &alloc[0]);
    CALL(StrCopyAppend_40eed0, (uint8_t *)tmp, prefixStr2, chinkaStr);

    vtbl = FIELD(uint32_t *, self, 0xb4);
    CALL_THIS(vtbl[0], self + 0xb4, tmp[0], tmp[1], tmp[2], tmp[3]);

    CALL(RefString_Release, (uint8_t *)str2, 1);
    CALL(RefString_Release, (uint8_t *)str1, 1);

    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x20) = 0xffffffff;
    FIELD(uint32_t, self, 0x24) = 0;

    return self;
}
