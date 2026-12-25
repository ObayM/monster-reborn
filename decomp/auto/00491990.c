#include "../decomp.h"

typedef struct ComInitTarget ComInitTarget;
struct ComInitTarget {
    uint8_t pad_00[0x18];
    uint32_t iface; /* 0x18 */
    uint32_t out_1c; /* 0x1c */
};
_Static_assert(offsetof(ComInitTarget, iface) == 0x18 && offsetof(ComInitTarget, out_1c) == 0x1c, "ComInitTarget");

GAME_FN(0x491990, THISCALL, uint32_t, DShowReader_CreateStream, (ComInitTarget *self)) {
    uint32_t hr = WIN32(CoCreateInstance,
                           ADDR(Movie_ClsidAMultiMediaStream), 0, 1, ADDR(Movie_IidIMediaStream), (uint32_t)&self->iface);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    uint32_t iface = self->iface;
    uint32_t vtbl = *(uint32_t *)iface;
    hr = CALL_STD(*(uint32_t *)(vtbl + 0x30), iface, 0, 0, 0);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    iface = self->iface;
    vtbl = *(uint32_t *)iface;
    hr = CALL_STD(*(uint32_t *)(vtbl + 0x3c), iface, 0, ADDR(Guid_IidDDrawStreamSample), 0, 0);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    iface = self->iface;
    vtbl = *(uint32_t *)iface;
    hr = CALL_STD(*(uint32_t *)vtbl, iface, ADDR(Movie_IidIMultiMediaStream), (uint32_t)&self->out_1c);
    return (hr & 0xffffff00u) | ((int32_t)hr >= 0 ? 1u : 0u);
}
