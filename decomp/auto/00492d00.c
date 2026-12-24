#include "../decomp.h"

/* Opens an MP3 file, skips an ID3v2 tag if present, validates the frame header,
   and fills a WAVEFORMAT(EX)-style description in the surrounding object. */
GAME_FN(0x492d00, THISCALL, uint32_t, Music_Load_492d00, (uint8_t *self, const char *path))
{
    static const uint32_t kBitrate[7][16] = {
        {0},
        {0,0x20,0x40,0x60,0x80,0xa0,0xc0,0xe0,0x100,0x120,0x140,0x160,0x180,0x1a0,0x1c0,0},
        {0,0x20,0x30,0x38,0x40,0x50,0x60,0x70,0x80,0xa0,0xc0,0xe0,0x100,0x140,0x180,0},
        {0,0x20,0x28,0x30,0x38,0x40,0x50,0x60,0x70,0x80,0xa0,0xc0,0xe0,0x100,0x140,0},
        {0,0x20,0x30,0x38,0x40,0x50,0x60,0x70,0x80,0x90,0xa0,0xb0,0xc0,0xe0,0x100,0},
        {0,0x08,0x10,0x18,0x20,0x28,0x30,0x38,0x40,0x50,0x60,0x70,0x80,0x90,0xa0,0},
        {0,0x08,0x10,0x18,0x20,0x28,0x30,0x38,0x40,0x50,0x60,0x70,0x80,0x90,0xa0,0}
    };
    static const uint32_t kSampleRate[8] = {
        44100, 48000, 32000, 0, 22050, 24000, 16000, 0
    };

    uint32_t h;
    uint32_t fileSize;
    uint32_t sz;
    uint32_t u;
    uint32_t iv;
    uint32_t bitrate;
    uint32_t sampleRate;
    uint32_t b2;
    uint32_t r;
    uint8_t b1;
    uint8_t b3;
    int32_t blockSize;

    h = CALL_STD(GAME_VAR(uint32_t, 0x5da190), (uint32_t)path, 0x80000000u, 1u, 0u, 3u, 0x80u, 0u);
    *(uint32_t *)(self - 0x34) = h;
    if (h == 0xffffffffu) {
        return 0xffffff00u;
    }

    fileSize = CALL_STD(GAME_VAR(uint32_t, 0x5da194), h, 0u);
    *(uint32_t *)(self - 0x10) = fileSize;
    *(uint32_t *)(self - 0x8) = 0u;
    if (*(uint32_t *)(self - 0x10) <= 0x80u) {
        return CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), h) & ~0xffu;
    }

    if (CALL_STD(GAME_VAR(uint32_t, 0x5da198), h,
                 (uint32_t)((uint8_t *)guest_frame() + 0x14), 10u,
                 (uint32_t)((uint8_t *)guest_frame() + 0x24), 0u) == 0u) {
        return CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), h) & ~0xffu;
    }

    if (((uint8_t *)guest_frame())[0x14] == 0x49u) {
        if (((uint8_t *)guest_frame())[0x15] != 0x44u ||
            ((uint8_t *)guest_frame())[0x16] != 0x33u) {
            return CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), h) & ~0xffu;
        }

        sz = ((uint8_t *)guest_frame())[0x1a];
        sz = (sz << 7) + ((uint8_t *)guest_frame())[0x1b];
        sz = (sz << 7) + ((uint8_t *)guest_frame())[0x1c];
        sz = (sz << 7) + ((uint8_t *)guest_frame())[0x1d];
        if (((uint8_t *)guest_frame())[0x17] >= 4u &&
            (((uint8_t *)guest_frame())[0x19] & 0x10u) != 0u) {
            sz += 0x14u;
        } else {
            sz += 0x0au;
        }

        if (*(uint32_t *)(self - 0x10) <= sz + 0x80u) {
            return (fileSize & ~0xffu) | 1u;
        }

        CALL_STD(GAME_VAR(uint32_t, 0x5da19c), h, sz, 0u, 0u);
        if (CALL_STD(GAME_VAR(uint32_t, 0x5da198), h,
                     (uint32_t)((uint8_t *)guest_frame() + 0x14), 4u,
                     (uint32_t)((uint8_t *)guest_frame() + 0x24), 0u) == 0u) {
            return CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), h) & ~0xffu;
        }

        *(uint32_t *)(self - 0x10) = *(uint32_t *)(self - 0x10) - sz;
        *(uint32_t *)(self - 0x8) = *(uint32_t *)(self - 0x8) + sz;
    }

    if (((uint8_t *)guest_frame())[0x14] != 0xffu) {
        return CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), h) & ~0xffu;
    }

    b1 = ((uint8_t *)guest_frame())[0x15];
    if ((b1 & 0xf8u) == 0u) {
        return CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), h) & ~0xffu;
    }

    iv = 4u - (((uint32_t)(b1 >> 1)) & 3u);
    if (iv == 4u) {
        return CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), h) & ~0xffu;
    }

    u = ((uint32_t)(uint8_t)(~b1) >> 3) & 1u;
    b2 = ((uint8_t *)guest_frame())[0x16];

    bitrate = kBitrate[iv + 3u * u][b2 >> 4];
    sampleRate = kSampleRate[((b2 >> 2) & 3u) + u * 4u];

    *(uint32_t *)(self - 0x30) = 0u;
    *(uint32_t *)(self - 0x2c) = 0u;
    *(uint32_t *)(self - 0x28) = 0u;
    *(uint32_t *)(self - 0x24) = 0u;
    *(uint32_t *)(self - 0x20) = 0u;
    *(uint32_t *)(self - 0x1c) = 0u;
    *(uint32_t *)(self - 0x18) = 0u;
    *(uint16_t *)(self - 0x14) = 0u;

    *(uint16_t *)(self - 0x20) = 0x000cu;
    *(uint16_t *)(self - 0x30) = 0x0055u;

    b3 = ((uint8_t *)guest_frame())[0x17];
    *(uint16_t *)(self - 0x2e) =
        (uint16_t)(((b3 & 0xc0u) != 0xc0u ? 1u : 0u) + 1u);
    *(uint32_t *)(self - 0x2c) = sampleRate;
    *(uint32_t *)(self - 0x28) = (bitrate * 1000u) / 8u;
    *(uint16_t *)(self - 0x24) = 1u;
    *(uint16_t *)(self - 0x22) = 0u;
    *(uint16_t *)(self - 0x1e) = 1u;
    *(uint32_t *)(self - 0x1c) = 2u;

    blockSize = (int32_t)(bitrate * 144000u) / (int32_t)sampleRate;
    *(uint16_t *)(self - 0x18) = (uint16_t)blockSize;
    *(uint16_t *)(self - 0x16) = 1u;
    *(uint16_t *)(self - 0x14) = 0x0571u;

    CALL_STD(GAME_VAR(uint32_t, 0x5da19c), h, 0xffffff80u, 0u, 2u);
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da198), h,
                 (uint32_t)((uint8_t *)guest_frame() + 0x10), 3u,
                 (uint32_t)((uint8_t *)guest_frame() + 0x24), 0u) == 0u) {
        return CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), h) & ~0xffu;
    }

    if (((uint8_t *)guest_frame())[0x10] == 0x54u &&
        ((uint8_t *)guest_frame())[0x11] == 0x41u &&
        ((uint8_t *)guest_frame())[0x12] == 0x47u) {
        *(uint8_t *)(self - 0x37) = 1u;
        *(uint32_t *)(self - 0x10) = *(uint32_t *)(self - 0x10) - 0x80u;
    }

    *(uint32_t *)(self - 0x10) = *(uint32_t *)(self - 0x10) - 4u;
    *(uint32_t *)(self - 0x8) = *(uint32_t *)(self - 0x8) + 4u;
    *(uint32_t *)(self - 0xc) = *(uint32_t *)(self - 0x10);

    r = CALL_STD(GAME_VAR(uint32_t, 0x5da19c), h, *(uint32_t *)(self - 0x8), 0u, 0u);
    *(uint8_t *)(self - 0x38) = 1u;
    return (r & ~0xffu) | 1u;
}
