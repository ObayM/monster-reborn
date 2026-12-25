#include "../decomp.h"

/* Builds a temporary descriptor object from fields of `this`, dispatches it through virtual methods, then destroys it */
typedef struct TempObj564ce0 {
    uint32_t vtbl;      /* 0x00 */
    uint32_t f04;       /* 0x04 */
    uint32_t f08;       /* 0x08 */
    uint32_t f0c;       /* 0x0c */
    uint32_t str1[4];   /* 0x10 */
    uint32_t f20;       /* 0x20 */
    uint32_t f24;       /* 0x24 */
    uint32_t f28;       /* 0x28 */
    uint32_t f2c;       /* 0x2c */
    uint32_t f30;       /* 0x30 */
    uint32_t str2[4];   /* 0x34 */
    uint32_t f44;       /* 0x44 */
    uint32_t f48;       /* 0x48 */
    uint8_t  b4c;       /* 0x4c */
    uint8_t  b4d;       /* 0x4d */
    uint8_t  b4e;       /* 0x4e */
    uint8_t  b4f;       /* 0x4f */
    uint32_t f50;       /* 0x50 */
    uint32_t f54;       /* 0x54 */
    uint32_t f58;       /* 0x58 */
    uint32_t f5c;       /* 0x5c */
    uint8_t  b60;       /* 0x60 */
} TempObj564ce0;
_Static_assert(sizeof(TempObj564ce0) == 0x64
    && offsetof(TempObj564ce0, vtbl) == 0x00
    && offsetof(TempObj564ce0, f0c) == 0x0c
    && offsetof(TempObj564ce0, str1) == 0x10
    && offsetof(TempObj564ce0, f20) == 0x20
    && offsetof(TempObj564ce0, f24) == 0x24
    && offsetof(TempObj564ce0, f28) == 0x28
    && offsetof(TempObj564ce0, f2c) == 0x2c
    && offsetof(TempObj564ce0, f30) == 0x30
    && offsetof(TempObj564ce0, str2) == 0x34
    && offsetof(TempObj564ce0, f44) == 0x44
    && offsetof(TempObj564ce0, f48) == 0x48
    && offsetof(TempObj564ce0, b4c) == 0x4c
    && offsetof(TempObj564ce0, b4d) == 0x4d
    && offsetof(TempObj564ce0, b4e) == 0x4e
    && offsetof(TempObj564ce0, b4f) == 0x4f
    && offsetof(TempObj564ce0, f50) == 0x50
    && offsetof(TempObj564ce0, f54) == 0x54
    && offsetof(TempObj564ce0, f58) == 0x58
    && offsetof(TempObj564ce0, f5c) == 0x5c,
    "TempObj564ce0 layout");

GAME_FN(0x564ce0, THISCALL, uint32_t, TextSprite_Draw4x, (uint8_t *self)) {
    uint32_t vt = FIELD(uint32_t, self, 0x00);
    if ((CALL_THIS(*(const uint32_t *)(vt + 0x3c), self) & 0xffu) == 0) {
        uint32_t s4, s8;
        CALL(Font_Measure, self + 0x80, &s4, &s8);
        if (s4 == 0 || s8 == 0) {
            s4 = 1;
            s8 = 1;
        }
        if (FIELD(uint8_t, self, 0xd4) != 0) {
            uint32_t t = s4;
            s4 = s8;
            s8 = t;
        }
        uint32_t vt2 = FIELD(uint32_t, self, 0x00);
        if (CALL_THIS(*(const uint32_t *)(vt2 + 0x68), self, s4, s8, 1) != 0) {
            return 1;
        }
    }

    TempObj564ce0 obj;

    CALL(TextImage_Init, &obj);

    CALL(String_AssignSub, obj.str1, self + 0x84, 0, GAME_VAR(uint32_t, String_NoPosition));

    obj.f20 = FIELD(uint32_t, self, 0x94);
    obj.f24 = FIELD(uint32_t, self, 0x98);
    obj.f28 = FIELD(uint32_t, self, 0x9c);
    obj.f2c = FIELD(uint32_t, self, 0xa0);
    obj.f30 = FIELD(uint32_t, self, 0xa4);

    CALL(String_AssignSub, obj.str2, self + 0xa8, 0, GAME_VAR(uint32_t, String_NoPosition));

    obj.f44 = FIELD(uint32_t, self, 0xb8);
    obj.f48 = FIELD(uint32_t, self, 0xbc);
    obj.b4c = FIELD(uint8_t, self, 0xc0);
    obj.b4d = FIELD(uint8_t, self, 0xc1);
    obj.b4e = FIELD(uint8_t, self, 0xc2);
    obj.f50 = FIELD(uint32_t, self, 0xc4);
    obj.f54 = FIELD(uint32_t, self, 0xc8);
    obj.f58 = FIELD(uint32_t, self, 0xcc);
    obj.f5c = FIELD(uint32_t, self, 0xd0);

    uint32_t val = (ORIG_STACK(uint32_t, 0x0c) & 0xffffff00u) | (uint32_t)FIELD(uint8_t, self, 0xd4);

    CALL(TextImage_SetVertical, &obj, val);
    CALL(TextImage_Draw4x, &obj);
    CALL(Blit_DispatchByMode, self, &obj, 0, 0, 0, 0, 0);

    FIELD(uint32_t, self, 0xd8) = 3;
    obj.vtbl = 0x5db48c;

    CALL(StrPair_Destroy, &obj.f0c);
    CALL(sub_4969f0, &obj);
    return 0;
}
