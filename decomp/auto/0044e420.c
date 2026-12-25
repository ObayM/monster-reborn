#include "../decomp.h"

/* builds a formatted text string and updates a vector and font state */
typedef struct StrObj {
    uint32_t f0;    /* 0x00 */
    uint8_t *ptr;   /* 0x04 */
    uint32_t len;   /* 0x08 */
    uint32_t extra; /* 0x0c */
} StrObj;
_Static_assert(offsetof(StrObj, f0) == 0x00 && offsetof(StrObj, ptr) == 0x04 &&
               offsetof(StrObj, len) == 0x08 && offsetof(StrObj, extra) == 0x0c,
               "StrObj");

GAME_FN(0x44e420, THISCALL, void, sub_44e420, (uint8_t *self, uint8_t *arg)) {
    uint8_t *empty = (uint8_t *)String_Empty;
    uint32_t argAddr = (uint32_t)(uintptr_t)arg;

    uint32_t r = CALL(sub_40f650, 0);
    CALL(Font_SetByIndex, self + 0xc0, r);
    CALL(sub_544b20, self + 0xc0, 0xe);
    CALL(sub_544b40, self + 0xc0, 0xffffffffu);
    CALL(Obj_SetField18, self + 0xc0, FIELD(uint32_t, self, 0x10));

    StrObj s1;
    s1.f0 = ORIG_STACK(uint32_t, 0x2c);
    s1.ptr = (uint8_t *)(uintptr_t)ORIG_STACK(uint32_t, 0x30);
    s1.len = ORIG_STACK(uint32_t, 0x34);
    s1.extra = ORIG_STACK(uint32_t, 0x38);
    ((uint8_t *)&s1.f0)[0] = (uint8_t)argAddr;

    StrObj s2;
    s2.f0 = ORIG_STACK(uint32_t, 0x3c);
    s2.ptr = (uint8_t *)(uintptr_t)ORIG_STACK(uint32_t, 0x40);
    s2.len = ORIG_STACK(uint32_t, 0x44);
    s2.extra = ORIG_STACK(uint32_t, 0x48);

    uint32_t out20 = ORIG_STACK(uint32_t, 0x20);
    uint32_t out28 = ORIG_STACK(uint32_t, 0x28);
    uint32_t charArg = ORIG_STACK(uint32_t, 0x1c);

    CALL(RefString_Release, &s1, 0);

    CALL(Vec_CopyDownSetEnd, self + 0x30,
              FIELD(uint32_t, self, 0x34),
              FIELD(uint32_t, self, 0x38));

    uint32_t counter = 0;
    CALL(Vector_InsertN_43c2d0, self + 0x30, FIELD(uint32_t, self, 0x38), 1, &counter);
    counter = 0;

    uint32_t outerLen = FIELD(uint32_t, arg, 0x8);
    if ((int32_t)outerLen > 0) {
        do {
            uint8_t *cp;
            if ((uint32_t)outerLen < counter || FIELD(uint32_t, arg, 0x4) == 0) {
                cp = empty;
            } else {
                CALL(sub_44ee30, arg);
                cp = (uint8_t *)(uintptr_t)(FIELD(uint32_t, arg, 0x4) + counter);
            }

            uint8_t ch = *cp;
            charArg = (charArg & 0xffffff00u) | (uint32_t)ch;
            CALL(StdString_AppendFill, &s1, 1, charArg);

            uint8_t *srcp = s1.ptr ? s1.ptr : empty;

            ((uint8_t *)&s2.f0)[0] = (uint8_t)argAddr;
            CALL(RefString_Release, &s2, 0);

            uint32_t slen = 0;
            while (srcp[slen] != 0) {
                slen++;
            }

            uint32_t ok = CALL(StrBuf_Reserve, &s2, slen, 1);
            if ((ok & 0xff) != 0) {
                uint8_t *dst = s2.ptr;
                uint32_t n4 = slen >> 2;
                uint32_t i = 0;
                for (; i < n4; i++) {
                    ((uint32_t *)dst)[i] = ((uint32_t *)srcp)[i];
                }
                i <<= 2;
                while (i < slen) {
                    dst[i] = srcp[i];
                    i++;
                }
                CALL(sub_402960, &s2, slen);
            }

            CALL(Str_Assign_544f80, self + 0xc0, &s2);
            CALL(RefString_Release, &s2, 1);

            CALL(Font_Measure, self + 0xc0, &out20, &out28);

            uint32_t scanLen = s1.len;
            uint8_t *scanPtr = s1.ptr;
            uint32_t idx = 0;
            uint32_t count = 0;
            uint8_t inSpace = 0;

            while ((int32_t)idx < (int32_t)scanLen) {
                uint8_t *p;

                if (inSpace) {
                    if ((uint32_t)scanLen < idx || scanPtr == NULL) {
                        p = empty;
                    } else {
                        uint8_t prev = scanPtr[-1];
                        if (prev != 0 && prev != 0xff) {
                            CALL(StrBuf_Reserve, &s1, scanLen, 0);
                            scanLen = s1.len;
                            scanPtr = s1.ptr;
                        }
                        if (scanPtr != NULL) {
                            scanPtr[-1] = 0xff;
                            scanLen = s1.len;
                            scanPtr = s1.ptr;
                        }
                        p = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)scanPtr + idx);
                    }

                    if (*p != 0x20) {
                        count++;
                        inSpace = 0;
                    }
                } else {
                    if ((uint32_t)scanLen < idx || scanPtr == NULL) {
                        p = empty;
                    } else {
                        CALL(sub_44ee30, &s1);
                        scanPtr = s1.ptr;
                        scanLen = s1.len;
                        p = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)scanPtr + idx);
                    }

                    if (*p == 0x20) {
                        inSpace = 1;
                    }
                }

                idx++;
            }

            uint32_t val = out20 - count - 5u;
            CALL(Vector_InsertN_43c2d0, self + 0x30, FIELD(uint32_t, self, 0x38), 1, &val);

            counter++;
            outerLen = FIELD(uint32_t, arg, 0x8);
        } while ((int32_t)counter < (int32_t)outerLen);
    }

    CALL(String_AssignSub, self + 0x18, arg, 0, GAME_VAR(uint32_t, String_NoPosition));
    CALL(Str_Assign_544f80, self + 0xc0, arg);
    CALL(TextSprite_Draw, self + 0x40);

    if (s1.ptr != NULL) {
        uint8_t al = s1.ptr[-1];
        if (al != 0 && al != 0xff) {
            s1.ptr[-1] = (uint8_t)(al - 1);
            return;
        }
        CALL(Mem_Free, s1.ptr - 1);
    }
}
