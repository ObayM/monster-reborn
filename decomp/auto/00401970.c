#include "../types/session.h"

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

/* compares the GUID at left against the one at the address right, word by word */
static int Guid_Equals(const uint32_t *left, uint32_t right)
{
    const uint32_t *other = (const uint32_t *)right;
    return (left[0] == other[0]) && (left[1] == other[1]) && (left[2] == other[2]) && (left[3] == other[3]);
}

GAME_FN(0x401970, THISCALL, uint32_t, Session_HostGame, (Session *self))
{
    volatile uint32_t address = 0;
    int32_t hr;
    uint16_t name[0x104];
    uint32_t obj, vtbl;
    BufDesc info = {0};
    DataDesc desc = {0};

    self->hosting = 1;

    hr = (int32_t)WIN32(CoCreateInstance,
                           (uint32_t)ADDR(Net_ClsidDplay8Address), (uint32_t)0, (uint32_t)7,
                           (uint32_t)ADDR(Net_IidDplay8Address), (uint32_t)&address);
    if (hr < 0) goto cleanup;

    obj = address;
    vtbl = *(uint32_t *)obj;
    hr = (int32_t)CALL_STD(*(uint32_t *)(vtbl + ADDRESS_SET_SP), obj, (uint32_t)self->provider);
    if (hr < 0) goto cleanup;

    if (self->port != 0) {
        const uint32_t *provider = self->provider;
        if (!Guid_Equals(provider, ADDR(Net_Dp8SpIpxGuid)) && !Guid_Equals(provider, ADDR(Net_Dp8SpModemGuid)) && !Guid_Equals(provider, ADDR(Net_Dp8SpSerialGuid))) {
            obj = address;
            vtbl = *(uint32_t *)obj;
            hr = (int32_t)CALL_STD(*(uint32_t *)(vtbl + ADDRESS_ADD_COMPONENT), obj, (uint32_t)ADDR(Session_HostAddress),
                                   (uint32_t)&self->port, (uint32_t)4, (uint32_t)2);
            if (hr < 0) goto cleanup;
        }
    }

    CALL(String_AnsiToWideChecked, (uint32_t)name, (uint32_t)self->player_name, (uint32_t)0x104);

    info.size = 0x18;
    info.flags = 1;
    info.buf = (uint32_t)name;

    obj = self->peer;
    vtbl = *(uint32_t *)obj;
    hr = (int32_t)CALL_STD(*(uint32_t *)(vtbl + PEER_SET_PEER_INFO), obj, (uint32_t)&info,
                           (uint32_t)0, (uint32_t)0, (uint32_t)0x80000000);
    if (hr < 0) goto cleanup;

    desc.size = 0x48;
    desc.r04 = 0;
    desc.f18 = self->app_guid[0];
    desc.f1c = self->app_guid[1];
    desc.f20 = self->app_guid[2];
    desc.f24 = self->app_guid[3];
    desc.f28 = self->max_players;
    desc.buf = (uint32_t)name;

    obj = self->peer;
    vtbl = *(uint32_t *)obj;
    hr = (int32_t)CALL_STD(*(uint32_t *)(vtbl + PEER_HOST), obj, (uint32_t)&desc,
                           (uint32_t)&address, (uint32_t)1, (uint32_t)0,
                           (uint32_t)0, (uint32_t)0, (uint32_t)1);

cleanup:
    if (address != 0) {
        obj = address;
        vtbl = *(uint32_t *)obj;
        CALL_STD(*(uint32_t *)(vtbl + 8), obj);    /* 8: IUnknown::Release */
    }
    return (uint32_t)hr;
}
