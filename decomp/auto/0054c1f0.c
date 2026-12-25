#include "../decomp.h"

typedef struct RefStrObj {
    uint8_t first;     /* 0x00 */
    uint8_t pad[3];    /* 0x01 */
    uint32_t ptr;      /* 0x04 */
    uint32_t len;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
} RefStrObj;
_Static_assert(offsetof(RefStrObj, first) == 0 && offsetof(RefStrObj, ptr) == 4 &&
               offsetof(RefStrObj, len) == 8 && offsetof(RefStrObj, cap) == 0xc &&
               sizeof(RefStrObj) == 16, "RefStrObj");

static void ReleaseSharedChar_54c1f0(uint32_t ptr) {
    if (ptr != 0) {
        uint8_t *hdr = (uint8_t *)(uintptr_t)(ptr - 1);
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, (uint32_t)(uintptr_t)hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
}

/* Normalizes a name, updates the object's wide string, and notifies an interface if present. */
GAME_FN(0x54c1f0, THISCALL, uint32_t, sub_54c1f0, (uint8_t *self, const char *param_2)) {
    RefStrObj A = {0, {0, 0, 0}, 0, 0, 0};
    RefStrObj B = {0, {0, 0, 0}, 0, 0, 0};
    RefStrObj C = {0, {0, 0, 0}, 0, 0, 0};
    uint8_t charBuf[0x104];
    uint16_t wideBuf[0x104];
    uint32_t iface;

    if (param_2 == (const char *)0) {
        return 0xffffffffu;
    }

    CALL_THIS(*(uint32_t *)(uintptr_t)(FIELD(uint32_t, self, 0) + 8), self);

    B.first = ORIG_STACK(uint8_t, 0x13);
    CALL(RefString_Release, &B, 0);

    A.first = ORIG_STACK(uint8_t, 0x13);
    CALL(RefString_Release, &A, 0);

    uint32_t nameLen = 0;
    while (param_2[nameLen] != '\0') {
        ++nameLen;
    }
    CALL(String_AssignN, &B, param_2, nameLen);

    uint32_t normalized = CALL(Path_Normalize, &C, &B);
    CALL(String_AssignSub, &A, normalized, 0, GAME_VAR(uint32_t, 0x5da354));
    CALL(RefString_Release, &C, 1);

    for (uint32_t i = 0; i < 0x104; ++i) {
        ((volatile uint8_t *)charBuf)[i] = 0;
    }

    uint32_t srcPtr = A.ptr;
    if (srcPtr == 0) {
        srcPtr = 0x5da40c;
    }
    CALL_STD(GAME_VAR(uint32_t, 0x5da074), charBuf, (const char *)(uintptr_t)srcPtr);

    for (uint32_t i = 0; i < 0x104; ++i) {
        wideBuf[i] = 0;
    }
    CALL_STD(GAME_VAR(uint32_t, 0x5da1f4), 0, 0, charBuf, 0xffffffffu, wideBuf, 0x104);

    uint32_t limit = GAME_VAR(uint32_t, 0x5dcc8c);
    CALL(WideStr_DetachCOW, self + 0x160);

    uint32_t curLen = FIELD(uint32_t, self, 0x168);
    uint32_t count = (curLen < limit) ? curLen : limit;
    if (count != 0) {
        uint32_t strPtr = FIELD(uint32_t, self, 0x164);
        uint32_t remain = curLen - count;
        CALL(MemMove16_54c510, strPtr, strPtr + count * 2, remain);

        uint32_t newLen = FIELD(uint32_t, self, 0x168) - count;
        if ((uint8_t)CALL(sub_54cf60, self + 0x160, newLen, 0) != 0) {
            uint32_t p = FIELD(uint32_t, self, 0x164);
            FIELD(uint32_t, self, 0x168) = newLen;
            *(uint16_t *)(uintptr_t)(p + newLen * 2) = 0;
        }
    }

    uint32_t wideLen = CALL(StrLenW_5c360e, wideBuf);
    CALL(Str54_Assign, self + 0x160, wideBuf, wideLen);
    CALL(CallThrough_54c010, self);

    if (FIELD(uint8_t, self, 0x179) == 0 || FIELD(uint32_t, self, 0x1a8) == 0) {
        CALL(RefString_Release, &A, 1);
        CALL(RefString_Release, &B, 1);
        return 0xffffffffu;
    }

    CALL(sub_54c030, self);

    uint32_t widePtr = FIELD(uint32_t, self, 0x164);
    if (widePtr == 0) {
        widePtr = 0x5dcc88;
    }

    uint32_t obj = FIELD(uint32_t, self, 0x1a8);
    uint32_t objVtbl = *(uint32_t *)(uintptr_t)obj;
    uint32_t result = CALL_STD(*(uint32_t *)(uintptr_t)(objVtbl + 0x40), obj, widePtr, 0);

    if (result != 0) {
        CALL_THIS(*(uint32_t *)(uintptr_t)(FIELD(uint32_t, self, 0) + 8), self);

        uint32_t aptr = A.ptr;
        ReleaseSharedChar_54c1f0(aptr);

        uint32_t bptr = B.ptr;
        A.ptr = 0;
        A.len = 0;
        A.cap = 0;
        ReleaseSharedChar_54c1f0(bptr);
        return 0xffffffffu;
    }

    CALL(sub_54c0a0, self);

    iface = ORIG_STACK(uint32_t, 0x24);
    obj = FIELD(uint32_t, self, 0x1a8);
    objVtbl = *(uint32_t *)(uintptr_t)obj;
    CALL_STD(*(uint32_t *)(uintptr_t)(objVtbl + 0x34), obj, &iface);

    uint32_t ifaceObj = iface;
    uint32_t ifaceVtbl = *(uint32_t *)(uintptr_t)ifaceObj;
    CALL_STD(*(uint32_t *)(uintptr_t)ifaceVtbl, ifaceObj, 0x5deae0, self + 0x1bc);

    if (FIELD(uint32_t, self, 0x1bc) != 0) {
        FIELD(uint8_t, self, 0x195) = 1;
    } else {
        FIELD(uint8_t, self, 0x195) = 0;
    }

    ifaceVtbl = *(uint32_t *)(uintptr_t)ifaceObj;
    CALL_STD(*(uint32_t *)(uintptr_t)(ifaceVtbl + 8), ifaceObj);

    uint32_t aptr = A.ptr;
    FIELD(uint8_t, self, 0x12d) = 1;
    ReleaseSharedChar_54c1f0(aptr);

    uint32_t bptr = B.ptr;
    A.ptr = 0;
    A.len = 0;
    A.cap = 0;
    ReleaseSharedChar_54c1f0(bptr);

    return 0;
}
