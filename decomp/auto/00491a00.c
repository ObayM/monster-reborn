#include "../decomp.h"

/* initializes the network connection object: optionally sets the server name, then creates and binds the DirectPlay-era COM interfaces */
GAME_FN(0x491a00, THISCALL, uint32_t, DShowReader_Open, (uint8_t *self, const char *server))
{
    uint16_t wbuf[260];
    uint8_t *base = self - 0x3c; /* object base; this pointer sits 0x3c bytes into it */
    uint32_t hr, ret;
    uint32_t p;

    if (server != (const char *)0) {
        ret = CALL(DShowReader_CreateStream, base);
        if ((uint8_t)ret == 0)
            return ret;
        WIN32(MultiByteToWideChar, 0, 0, server, 0xffffffffu, wbuf, 0x104);
        p = FIELD(uint32_t, base, 0x18);
        hr = CALL_STD((*(uint32_t **)p)[0x40 / 4], p, wbuf, 0xc);
        if ((int32_t)hr < 0)
            return hr & 0xffffff00u;
    }

    p = FIELD(uint32_t, base, 0x1c);
    hr = CALL_STD((*(uint32_t **)p)[0x10 / 4], p, ADDR(Guid_IidDDrawStreamSample), base + 0x20);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    p = FIELD(uint32_t, base, 0x20);
    hr = CALL_STD((*(uint32_t **)p)[0x00 / 4], p, ADDR(DShow_IidIAudioMediaStream), base + 0x28);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    p = FIELD(uint32_t, base, 0x28);
    hr = CALL_STD((*(uint32_t **)p)[0x24 / 4], p, base + 0x04);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    hr = WIN32(CoCreateInstance, ADDR(Guid_ClsidAudioData), 0, 1, ADDR(DShow_Iid54C719C0), base + 0x2c);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    p = FIELD(uint32_t, base, 0x2c);
    hr = CALL_STD((*(uint32_t **)p)[0x1c / 4], p, base + 0x04);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    {
        uint32_t p3 = FIELD(uint32_t, base, 0x28);
        uint32_t p4 = FIELD(uint32_t, base, 0x2c);
        hr = CALL_STD((*(uint32_t **)p3)[0x2c / 4], p3, p4, 0, base + 0x24);
        if ((int32_t)hr < 0)
            return hr & 0xffffff00u;
    }

    p = FIELD(uint32_t, base, 0x18);
    hr = CALL_STD((*(uint32_t **)p)[0x34 / 4], p, base + 0x30);
    return (hr & 0xffffff00u) | ((int32_t)hr >= 0 ? 1u : 0u);
}
