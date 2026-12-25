#include "../decomp.h"

typedef struct StrSlot {
    uint8_t byte0;   /* 0x00 */
    uint8_t pad[3];  /* 0x01 */
    uint32_t ptr;    /* 0x04 */
    uint32_t f8;     /* 0x08 */
    uint32_t fc;     /* 0x0c */
} StrSlot;
_Static_assert(sizeof(StrSlot) == 0x10 &&
               offsetof(StrSlot, ptr) == 0x04 &&
               offsetof(StrSlot, f8) == 0x08 &&
               offsetof(StrSlot, fc) == 0x0c, "StrSlot");

static void ReleaseStringRef_546460(uint32_t p) {
    if (p != 0) {
        uint8_t *rc = (uint8_t *)(uint32_t)(p - 1);
        uint8_t c = *rc;
        if (c == 0 || c == 0xff) {
            (void)CALL(Mem_Free, p - 1);
        } else {
            *rc = (uint8_t)(c - 1);
        }
    }
}

/* initializes the SPI/IF picture device, constructs its module path and resolves entry points */
GAME_FN(0x546460, THISCALL, uint32_t, PictureDevice_Init, (uint8_t *self, uint8_t *param2)) {
    StrSlot A = {0}, B = {0}, C = {0}, D = {0};
    uint32_t vt;
    uint32_t v1, v2, v3;
    uint32_t hmod, filename, r, val2, supported;
    uint32_t bp;
    uint8_t low = (uint8_t)(uint32_t)param2;

    B.byte0 = low;
    (void)CALL(RefString_Release, (uint32_t)&B, 0u);

    vt = FIELD(uint32_t, param2, 0x00);
    v1 = CALL_THIS(FIELD(uint32_t, (uint8_t *)vt, 0x28), (uint32_t)param2, (uint32_t)&C);
    (void)CALL(String_AssignSub, (uint32_t)&B, v1, 0u, GAME_VAR(uint32_t, String_NoPosition));
    (void)CALL(RefString_Release, (uint32_t)&C, 1u);

    A.byte0 = low;
    (void)CALL(RefString_Release, (uint32_t)&A, 0u);

    v2 = CALL(String_ConcatCStr_492990, (uint32_t)&D, (uint32_t)STR(0x5ecb40, "spi/if"), (uint32_t)&B);
    v3 = CALL(String_ConcatCStr_404300, (uint32_t)&C, v2, (uint32_t)STR(0x5ecb38, ".spi"));
    (void)CALL(String_AssignSub, (uint32_t)&A, v3, 0u, GAME_VAR(uint32_t, String_NoPosition));

    (void)CALL(RefString_Release, (uint32_t)&C, 1u);
    (void)CALL(RefString_Release, (uint32_t)&D, 1u);
    (void)CALL(Path_Normalize, (uint32_t)&D, (uint32_t)&A);
    (void)CALL(RefString_Release, (uint32_t)&D, 1u);

    filename = (A.ptr != 0) ? A.ptr : String_Empty;
    hmod = WIN32(LoadLibraryA, filename);
    FIELD(uint32_t, self, 0x14) = hmod;

    if (hmod == 0) {
        (void)CALL(RefString_Release, (uint32_t)&A, 1u);
        (void)CALL(RefString_Release, (uint32_t)&B, 1u);
        return 1;
    }

    FIELD(uint32_t, self, 0x18) =
        WIN32(GetProcAddress, hmod, (uint32_t)STR(0x5ecb2c, "IsSupported"));
    FIELD(uint32_t, self, 0x1c) =
        WIN32(GetProcAddress, hmod, (uint32_t)STR(0x5ecb1c, "GetPictureInfo"));
    FIELD(uint32_t, self, 0x20) =
        WIN32(GetProcAddress, hmod, (uint32_t)STR(0x5ecb10, "GetPicture"));
    FIELD(uint32_t, self, 0x24) = (uint32_t)param2;

    vt = FIELD(uint32_t, param2, 0x00);
    r = CALL_THIS(FIELD(uint32_t, (uint8_t *)vt, 0x30), (uint32_t)param2);
    if (r < 0x800u) {
        (void)CALL(RefString_Release, (uint32_t)&A, 1u);
        bp = B.ptr;
        ReleaseStringRef_546460(bp);
        return 1;
    }

    vt = FIELD(uint32_t, param2, 0x00);
    val2 = CALL_THIS(FIELD(uint32_t, (uint8_t *)vt, 0x2c), (uint32_t)param2);
    supported = CALL_STD(FIELD(uint32_t, self, 0x18), 0u, val2);

    if (supported != 0) {
        ReleaseStringRef_546460(A.ptr);
        bp = B.ptr;
        A.ptr = 0;
        A.f8 = 0;
        A.fc = 0;
        ReleaseStringRef_546460(bp);
        return 0;
    }

    vt = FIELD(uint32_t, self, 0x00);
    (void)CALL_THIS(FIELD(uint32_t, (uint8_t *)vt, 0x10), (uint32_t)self);

    ReleaseStringRef_546460(A.ptr);
    bp = B.ptr;
    A.ptr = 0;
    A.f8 = 0;
    A.fc = 0;
    ReleaseStringRef_546460(bp);
    return 1;
}
