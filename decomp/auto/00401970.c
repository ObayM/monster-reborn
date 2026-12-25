#include "../decomp.h"

/* creates a COM object, configures it, and streams a description of this object to the sink at self+0x04 */
typedef struct {
    uint32_t size;    /* 0x00 */
    uint32_t flags;   /* 0x04 */
    uint32_t buf;     /* 0x08 */
    uint32_t r0c;     /* 0x0c */
    uint32_t r10;     /* 0x10 */
    uint32_t r14;     /* 0x14 */
} BufDesc;
_Static_assert(sizeof(BufDesc) == 0x18, "BufDesc");

typedef struct {
    uint32_t size;    /* 0x00 */
    uint32_t r04;     /* 0x04 */
    uint32_t r08;     /* 0x08 */
    uint32_t r0c;     /* 0x0c */
    uint32_t r10;     /* 0x10 */
    uint32_t r14;     /* 0x14 */
    uint32_t f18;     /* 0x18 */
    uint32_t f1c;     /* 0x1c */
    uint32_t f20;     /* 0x20 */
    uint32_t f24;     /* 0x24 */
    uint32_t f28;     /* 0x28 */
    uint32_t r2c;     /* 0x2c */
    uint32_t buf;     /* 0x30 */
    uint32_t r34;     /* 0x34 */
    uint32_t r38;     /* 0x38 */
    uint32_t r3c;     /* 0x3c */
    uint32_t r40;     /* 0x40 */
    uint32_t r44;     /* 0x44 */
} DataDesc;
_Static_assert(sizeof(DataDesc) == 0x48, "DataDesc");

static int GuidEq4(const uint32_t *a, uint32_t baddr)
{
    const uint32_t *b = (const uint32_t *)baddr;
    return (a[0] == b[0]) && (a[1] == b[1]) && (a[2] == b[2]) && (a[3] == b[3]);
}

GAME_FN(0x401970, THISCALL, uint32_t, Session_HostGame, (uint8_t *self))
{
    volatile uint32_t iface = 0;
    int32_t hr;
    uint16_t buf[0x104];
    uint32_t obj, vtbl;
    BufDesc a = {0};
    DataDesc b = {0};

    FIELD(uint32_t, self, 0x278) = 1;

    hr = (int32_t)WIN32(CoCreateInstance,
                           (uint32_t)0x5ddb20, (uint32_t)0, (uint32_t)7,
                           (uint32_t)0x5ddb10, (uint32_t)&iface);
    if (hr < 0) goto cleanup;

    obj = iface;
    vtbl = *(uint32_t *)obj;
    hr = (int32_t)CALL_STD(*(uint32_t *)(vtbl + 0x34), obj, (uint32_t)(self + 0x290));
    if (hr < 0) goto cleanup;

    if (FIELD(uint32_t, self, 0x44) != 0) {
        const uint32_t *g = (const uint32_t *)(self + 0x290);
        if (!GuidEq4(g, 0x5ddae0) && !GuidEq4(g, 0x5ddad0) && !GuidEq4(g, 0x5ddab0)) {
            obj = iface;
            vtbl = *(uint32_t *)obj;
            hr = (int32_t)CALL_STD(*(uint32_t *)(vtbl + 0x48), obj, (uint32_t)0x5eb424,
                                   (uint32_t)(self + 0x44), (uint32_t)4, (uint32_t)2);
            if (hr < 0) goto cleanup;
        }
    }

    CALL(String_AnsiToWideChecked, (uint32_t)buf, (uint32_t)(self + 0x48), (uint32_t)0x104);

    a.size = 0x18;
    a.flags = 1;
    a.buf = (uint32_t)buf;

    obj = FIELD(uint32_t, self, 0x04);
    vtbl = *(uint32_t *)obj;
    hr = (int32_t)CALL_STD(*(uint32_t *)(vtbl + 0x50), obj, (uint32_t)&a,
                           (uint32_t)0, (uint32_t)0, (uint32_t)0x80000000);
    if (hr < 0) goto cleanup;

    b.size = 0x48;
    b.r04 = 0;
    b.f18 = FIELD(uint32_t, self, 0x20);
    b.f1c = FIELD(uint32_t, self, 0x24);
    b.f20 = FIELD(uint32_t, self, 0x28);
    b.f24 = FIELD(uint32_t, self, 0x2c);
    b.f28 = FIELD(uint32_t, self, 0x40);
    b.buf = (uint32_t)buf;

    obj = FIELD(uint32_t, self, 0x04);
    vtbl = *(uint32_t *)obj;
    hr = (int32_t)CALL_STD(*(uint32_t *)(vtbl + 0x24), obj, (uint32_t)&b,
                           (uint32_t)&iface, (uint32_t)1, (uint32_t)0,
                           (uint32_t)0, (uint32_t)0, (uint32_t)1);

cleanup:
    if (iface != 0) {
        uint32_t o = iface;
        uint32_t vt = *(uint32_t *)o;
        CALL_STD(*(uint32_t *)(vt + 8), o);
    }
    return (uint32_t)hr;
}
