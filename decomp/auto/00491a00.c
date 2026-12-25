#include "../types/audio_reader.h"

/* sets up the reader's DirectShow audio stream, optionally using a server name */
GAME_FN(0x491a00, THISCALL, uint32_t, DShowReader_Open, (uint8_t *self, const char *server))
{
    uint16_t wbuf[260];
    DShowReader *reader = (DShowReader *)(self - 0x3c); /* the object base; this pointer sits 0x3c bytes into it */
    uint32_t hr, ret;
    uint32_t com;

    if (server != NULL) {
        ret = CALL(DShowReader_CreateStream, reader);
        if ((uint8_t)ret == 0)
            return ret;
        WIN32(MultiByteToWideChar, 0, 0, server, 0xffffffffu, wbuf, 0x104);
        com = reader->multimedia_stream;
        hr = CALL_STD((*(uint32_t **)com)[0x40 / 4], com, wbuf, 0xc);
        if ((int32_t)hr < 0)
            return hr & 0xffffff00u;
    }

    com = reader->stream_1c;
    hr = CALL_STD((*(uint32_t **)com)[0x10 / 4], com, 0x5deb00u, &reader->media_stream);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    com = reader->media_stream;
    hr = CALL_STD((*(uint32_t **)com)[0x00 / 4], com, 0x5deab0u, &reader->audio_stream);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    com = reader->audio_stream;
    hr = CALL_STD((*(uint32_t **)com)[0x24 / 4], com, &reader->format);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    hr = WIN32(CoCreateInstance, 0x5deaf0u, 0, 1, 0x5deaa0u, &reader->audio_data);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    com = reader->audio_data;
    hr = CALL_STD((*(uint32_t **)com)[0x1c / 4], com, &reader->format);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    {
        uint32_t audio = reader->audio_stream;
        uint32_t data = reader->audio_data;
        hr = CALL_STD((*(uint32_t **)audio)[0x2c / 4], audio, data, 0, &reader->com_24);
        if ((int32_t)hr < 0)
            return hr & 0xffffff00u;
    }

    com = reader->multimedia_stream;
    hr = CALL_STD((*(uint32_t **)com)[0x34 / 4], com, &reader->sample);
    return (hr & 0xffffff00u) | ((int32_t)hr >= 0 ? 1u : 0u);
}
