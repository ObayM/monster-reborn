#include "../decomp.h"

/* Builds a DSBUFFERDESC and asks DirectSound to create a sound buffer. */
typedef struct SoundBufferDesc {
    uint32_t dwSize;         /* 0x00 */
    uint32_t dwFlags;        /* 0x04 */
    uint32_t dwBufferBytes;  /* 0x08 */
    uint32_t dwReserved;     /* 0x0c */
    uint32_t lpwfxFormat;    /* 0x10 */
} SoundBufferDesc;
_Static_assert(offsetof(SoundBufferDesc, dwSize) == 0x00 &&
               offsetof(SoundBufferDesc, dwFlags) == 0x04 &&
               offsetof(SoundBufferDesc, dwBufferBytes) == 0x08 &&
               offsetof(SoundBufferDesc, dwReserved) == 0x0c &&
               offsetof(SoundBufferDesc, lpwfxFormat) == 0x10, "SoundBufferDesc");

typedef struct SoundBufferCreator {
    uint32_t *vtbl;          /* 0x00 */
    void *dsWrapper;         /* 0x04 */
    uint32_t buffer;         /* 0x08 */
    void *formatSource;      /* 0x0c */
    uint8_t pad[0x0c];       /* 0x10 */
    uint32_t formatSize;     /* 0x1c */
    uint32_t sourceArg;      /* 0x20 */
} SoundBufferCreator;
_Static_assert(offsetof(SoundBufferCreator, vtbl) == 0x00 &&
               offsetof(SoundBufferCreator, dsWrapper) == 0x04 &&
               offsetof(SoundBufferCreator, buffer) == 0x08 &&
               offsetof(SoundBufferCreator, formatSource) == 0x0c &&
               offsetof(SoundBufferCreator, formatSize) == 0x1c &&
               offsetof(SoundBufferCreator, sourceArg) == 0x20, "SoundBufferCreator");

GAME_FN(0x48fc60, THISCALL, uint32_t, StreamBuffer_CreateBuffer, (SoundBufferCreator *self, uint32_t param))
{
    SoundBufferDesc desc;
    void *helper;
    uint32_t *vtbl;
    uint32_t result;
    void *ds;
    void *dsWrapper;

    desc.dwSize = 0;
    self->sourceArg = param;
    desc.dwFlags = 0;
    desc.dwSize = 0x14;
    desc.dwBufferBytes = 0;
    desc.dwFlags = 0x18088;
    desc.dwReserved = 0;
    desc.lpwfxFormat = 0;

    helper = self->formatSource;
    vtbl = *(uint32_t **)helper;
    result = CALL_THIS(vtbl[0x28 / 4], helper, param);
    self->formatSize = result;
    desc.dwBufferBytes = result;

    helper = self->formatSource;
    vtbl = *(uint32_t **)helper;
    result = CALL_THIS(vtbl[0x20 / 4], helper);
    desc.lpwfxFormat = result;

    dsWrapper = self->dsWrapper;
    ds = (void *)FIELD(uint32_t, dsWrapper, 0x04);
    vtbl = *(uint32_t **)ds;

    if ((int32_t)CALL_STD(vtbl[0x0c / 4], ds, &desc, &self->buffer, 0) < 0)
        return 0;

    CALL_THIS(self->vtbl[0x1c / 4], self);
    return self->buffer;
}
